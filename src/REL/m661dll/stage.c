#define _MATH_H
#include "REL/m661dll/m661.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double atan2(double y, double x);

extern int __float_nan[];
extern int __float_huge[];

#define INFINITY (*(float *)__float_huge)
#define NAN (*(float *)__float_nan)

#pragma cplusplus on
extern inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0) {
        return 0;
    } else if (x) {
        return NAN;
    }
    return INFINITY;
}
#pragma cplusplus reset

s32 lbl_1_data_100[35] = {
    DATANUM(DATA_m661, 0x00), DATANUM(DATA_m661, 0x01), DATANUM(DATA_m661, 0x02), DATANUM(DATA_m661, 0x03), DATANUM(DATA_m661, 0x04),
    DATANUM(DATA_m661, 0x05), DATANUM(DATA_m661, 0x06), DATANUM(DATA_m661, 0x07), DATANUM(DATA_m661, 0x08), DATANUM(DATA_m661, 0x09),
    DATANUM(DATA_m661, 0x0A), DATANUM(DATA_m661, 0x0B), DATANUM(DATA_m661, 0x0C), DATANUM(DATA_m661, 0x0D), DATANUM(DATA_m661, 0x0E),
    DATANUM(DATA_m661, 0x0F), DATANUM(DATA_m661, 0x10), DATANUM(DATA_m661, 0x11), DATANUM(DATA_m661, 0x12), DATANUM(DATA_m661, 0x13),
    DATANUM(DATA_m661, 0x14), DATANUM(DATA_m661, 0x15), DATANUM(DATA_m661, 0x16), DATANUM(DATA_m661, 0x17), DATANUM(DATA_m661, 0x18),
    DATANUM(DATA_m661, 0x19), DATANUM(DATA_m661, 0x1A), DATANUM(DATA_m661, 0x1B), DATANUM(DATA_m661, 0x1C), DATANUM(DATA_m661, 0x1D),
    DATANUM(DATA_m661, 0x1E), DATANUM(DATA_m661, 0x1F), DATANUM(DATA_m661, 0x20), DATANUM(DATA_m661, 0x21), DATANUM(DATA_m661, 0x22),
};

s32 fn_1_88B8(void)
{
    MGACTOR_PARAM param;
    s32 i;

    fn_1_3D0();
    fn_1_C8D4();
    fn_1_3D7C();
    fn_1_8E50();
    fn_1_949C();
    lbl_1_bss_1E3C[2].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_100[0], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1E3C[2].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_1E3C[2].mdlId, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_1E3C[2].mdlId, 0);
    lbl_1_bss_1E3C[2].pos.x = 0.0f;
    lbl_1_bss_1E3C[2].pos.y = 0.0f;
    lbl_1_bss_1E3C[2].pos.z = 0.0f;
    lbl_1_bss_1E3C[2].rot.x = 0.0f;
    lbl_1_bss_1E3C[2].rot.y = 0.0f;
    lbl_1_bss_1E3C[2].rot.z = 0.0f;
    lbl_1_bss_1960.colMdlId = lbl_1_bss_1E3C[2].mdlId;
    MgActorColMapInit(&lbl_1_bss_1960.colMdlId, 1, 10);
    param.height = 150.0f;
    param.radius = 50.0f;
    param.type = 0;
    param.attr = 0x8000;
    param.narrowHook = fn_1_68A8;
    param.correctHookParam = 0;
    param.correctHook = fn_1_6928;
    for (i = 0; i < 2; i++) {
        param.param = i;
        lbl_1_bss_1960.player[i] = MgPlayerCreate(lbl_1_bss_1C04[i].playerNo, &param, 4, HU3D_CAM0,
            ~(MGPLAYER_ACTFLAG_JUMP | MGPLAYER_ACTFLAG_PUNCH | MGPLAYER_ACTFLAG_KICK | MGPLAYER_ACTFLAG_HIPDROP | MGPLAYER_ACTFLAG_STUN), NULL);
        lbl_1_bss_1E3C[i].mdlId = lbl_1_bss_1960.player[i]->actor->mdlId;
        lbl_1_bss_1960.player[i]->actor->pos.x = lbl_1_bss_1C04[i].pos.x;
        lbl_1_bss_1960.player[i]->actor->pos.y = lbl_1_bss_1C04[i].pos.y;
        lbl_1_bss_1960.player[i]->actor->pos.z = lbl_1_bss_1C04[i].pos.z;
        lbl_1_bss_1960.player[i]->actor->rotY = lbl_1_bss_1C04[i].rot.y;
        Hu3DModelShadowSet(lbl_1_bss_1E3C[i].mdlId);
        Hu3DModelShadowDispOn(lbl_1_bss_1960.player[i]->actor->mdlId);
        Hu3DModelLayerSet(lbl_1_bss_1960.player[i]->actor->mdlId, 1);
        Hu3DMotionTimeSet(lbl_1_bss_1E3C[i].mdlId, 20.0f);
        CharModelStepSet(lbl_1_bss_1C04[i].charNo, 0);
        lbl_1_bss_1C04[i].unk58 = 1;
        lbl_1_bss_1C04[i].unk30 = 1;
        lbl_1_bss_1C04[i].unk1B = 1;
        CharModelVoiceFlagSet(lbl_1_bss_1C04[i].charNo, 1);
    }
    CharEffectLayerSet(1);
    for (i = 35; i < 113; i++) {
        Hu3DModelAmbSet(lbl_1_bss_1E3C[i].mdlId, 0.7f, 0.7f, 0.7f);
    }
    for (i = 98; i <= 112; i++) {
        Hu3DModelAmbSet(lbl_1_bss_1E3C[i].mdlId, 0.7f, 0.7f, 0.7f);
    }
    fn_1_2B58();
    fn_1_EB8();
    fn_1_A6C0();
    fn_1_249A8();
    lbl_1_bss_196C.timer = fn_1_2FC4(0, 20, 0, 288.0f, 64.0f);
    lbl_1_bss_1C04[0].comRouteSide = 2;
    lbl_1_bss_1C04[1].comRouteSide = 2;
    return 0;
}

s32 fn_1_8DD4(void)
{
    s32 result;

    result = 0;
    result = fn_1_AAB4();
    fn_1_71C();
    fn_1_2B58();
    fn_1_24E8();
    return result;
}

s32 fn_1_8E14(void)
{
    s32 result;

    result = 0;
    fn_1_AAB4();
    fn_1_71C();
    fn_1_2B58();
    fn_1_24E8();
    return result;
}

void fn_1_8E50(void)
{
    HuVecF pos[16] = {
        { -650.0f, 0.0f, -650.0f },
        { -225.0f, 0.0f, -650.0f },
        { 225.0f, 0.0f, -650.0f },
        { 650.0f, 0.0f, -650.0f },
        { -650.0f, 0.0f, -225.0f },
        { -225.0f, 0.0f, -225.0f },
        { 225.0f, 0.0f, -225.0f },
        { 650.0f, 0.0f, -225.0f },
        { -650.0f, 0.0f, 225.0f },
        { -225.0f, 0.0f, 225.0f },
        { 225.0f, 0.0f, 225.0f },
        { 650.0f, 0.0f, 225.0f },
        { -650.0f, 0.0f, 650.0f },
        { -225.0f, 0.0f, 650.0f },
        { 225.0f, 0.0f, 650.0f },
        { 650.0f, 0.0f, 650.0f },
    };
    s16 i;
    s16 fileNo;
    s16 no;

    for (i = 3, fileNo = 1, no = 0; i <= 25; i++, fileNo++, no++) {
        lbl_1_bss_1E3C[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_100[fileNo], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_1E3C[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1E3C[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_1E3C[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_1E3C[i].mdlId, 0);
        if (i == 17 || i == 24) {
            Hu3DModelLayerSet(lbl_1_bss_1E3C[i].mdlId, 1);
        }
        if (i == 18 || i == 19 || i == 20 || i == 21) {
            Hu3DModelLayerSet(lbl_1_bss_1E3C[i].mdlId, 2);
        }
        if (i == 3 || i == 24 || i == 25) {
            Hu3DModelShadowMapSet(lbl_1_bss_1E3C[i].mdlId);
            lbl_1_bss_1E3C[i].unk10 = pos[no];
        }
        Hu3DMotionTimeSet(lbl_1_bss_1E3C[i].mdlId, 0.0f);
        if (i == 14 || i == 15 || i == 17) {
            Hu3DModelAttrSet(lbl_1_bss_1E3C[i].mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_1E3C[i].mdlId, 1.0f);
            if (i == 17) {
                Hu3DMotionTimeSet(lbl_1_bss_1E3C[i].mdlId, 1100.0f);
            }
        } else {
            Hu3DModelAttrReset(lbl_1_bss_1E3C[i].mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_1E3C[i].mdlId, 0.0f);
        }
        lbl_1_bss_1E3C[i].pos.x = 0.0f;
        lbl_1_bss_1E3C[i].pos.y = 0.0f;
        lbl_1_bss_1E3C[i].pos.z = 0.0f;
        lbl_1_bss_1E3C[i].rot.x = 0.0f;
        lbl_1_bss_1E3C[i].rot.y = 0.0f;
        lbl_1_bss_1E3C[i].rot.z = 0.0f;
    }
    for (i = 26, fileNo = 24; i <= 34; i++, fileNo++) {
        lbl_1_bss_1E3C[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_100[fileNo], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_1E3C[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_1E3C[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_1E3C[i].mdlId, 0);
        Hu3DMotionTimeSet(lbl_1_bss_1E3C[i].mdlId, 0.0f);
        Hu3DModelAttrReset(lbl_1_bss_1E3C[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_1E3C[i].mdlId, 0.0f);
        lbl_1_bss_1E3C[i].pos.x = 0.0f;
        lbl_1_bss_1E3C[i].pos.y = 0.0f;
        lbl_1_bss_1E3C[i].pos.z = 0.0f;
        lbl_1_bss_1E3C[i].rot.x = 0.0f;
        lbl_1_bss_1E3C[i].rot.y = 0.0f;
        lbl_1_bss_1E3C[i].rot.z = 0.0f;
    }
}

/* The creatures: 98-112 (only 98, the leader, is shown) and the 63 that are put about the stage. */
void fn_1_949C(void)
{
    s16 no;
    s16 k;
    s16 i;
    s16 hitF;
    s16 j;
    s16 count;
    float dist;
    float cornerDist2;
    float len;
    float t;
    float edge[6][4];
    HuVecF normal[2] = { { 1.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 1.0f } };
    HuVecF pos;
    HuVecF dir;
    HuVecF sgn;
    HuVecF hit;
    HuVecF base;
    float time;
    float dot;

    edge[0][0] = -600.0f;
    edge[0][1] = -800.0f;
    edge[0][2] = -800.0f;
    edge[0][3] = -600.0f;
    edge[1][0] = 600.0f;
    edge[1][1] = 800.0f;
    edge[1][2] = -800.0f;
    edge[1][3] = -600.0f;
    edge[2][0] = -1160.0f;
    edge[2][1] = 860.0f;
    edge[3][0] = 1160.0f;
    edge[3][1] = 860.0f;
    cornerDist2 = 500.0f;
    cornerDist2 *= cornerDist2;
    for (no = 98, i = 63; no <= 112; no++, i++) {
        lbl_1_bss_1E3C[no].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_100[33], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_1E3C[no].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_1E3C[no].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_1E3C[no].mdlId, 0);
        Hu3DModelScaleSet(lbl_1_bss_1E3C[no].mdlId, 0.6f, 0.6f, 0.6f);
        Hu3DModelShadowSet(lbl_1_bss_1E3C[no].mdlId);
        Hu3DModelShadowDispOn(lbl_1_bss_1E3C[no].mdlId);
        lbl_1_bss_10[i].motId[0]
            = Hu3DJointMotion(lbl_1_bss_1E3C[no].mdlId, HuDataSelHeapReadNum(DATANUM(DATA_m661, 0x23), HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_10[i].motId[1]
            = Hu3DJointMotion(lbl_1_bss_1E3C[no].mdlId, HuDataSelHeapReadNum(DATANUM(DATA_m661, 0x24), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DMotionSet(lbl_1_bss_1E3C[no].mdlId, lbl_1_bss_10[i].motId[0]);
        Hu3DModelAttrSet(lbl_1_bss_1E3C[no].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_1E3C[no].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_1E3C[no].mdlId, 1.0f);
        lbl_1_bss_1E3C[no].pos.x = -290.8f;
        lbl_1_bss_1E3C[no].pos.y = 50.0f;
        lbl_1_bss_1E3C[no].pos.z = 670.3f;
        lbl_1_bss_1E3C[no].rot.x = 0.0f;
        lbl_1_bss_1E3C[no].rot.y = 0.0f;
        lbl_1_bss_1E3C[no].rot.z = 0.0f;
        lbl_1_bss_10[i].dispF = 0;
        lbl_1_bss_10[i].motNo = lbl_1_bss_10[i].motNoPrev = 0;
        lbl_1_bss_10[i].nearF[0] = -1;
        lbl_1_bss_10[i].nearF[1] = -1;
        lbl_1_bss_10[i].nearFPrev[0] = -1;
        lbl_1_bss_10[i].nearFPrev[1] = -1;
    }
    lbl_1_bss_10[63].dispF = 1;
    Hu3DModelAttrReset(lbl_1_bss_1E3C[98].mdlId, HU3D_ATTR_DISPOFF);
    for (no = 35, i = 0, j = 0; no < 98; no++, i++, j++) {
        lbl_1_bss_1E3C[no].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_100[34], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_1E3C[no].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1E3C[no].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_1E3C[no].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_1E3C[no].mdlId, 1);
        lbl_1_bss_10[i].motId[0]
            = Hu3DJointMotion(lbl_1_bss_1E3C[no].mdlId, HuDataSelHeapReadNum(DATANUM(DATA_m661, 0x25), HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_10[i].motId[1]
            = Hu3DJointMotion(lbl_1_bss_1E3C[no].mdlId, HuDataSelHeapReadNum(DATANUM(DATA_m661, 0x26), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DMotionSet(lbl_1_bss_1E3C[no].mdlId, lbl_1_bss_10[i].motId[0]);
        Hu3DModelAttrSet(lbl_1_bss_1E3C[no].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_1E3C[no].mdlId, 1.0f);
        Hu3DModelShadowSet(lbl_1_bss_1E3C[no].mdlId);
        Hu3DModelShadowDispOn(lbl_1_bss_1E3C[no].mdlId);
        time = fn_1_3D04(100.0f);
        Hu3DMotionTimeSet(lbl_1_bss_1E3C[no].mdlId, time);
        Hu3DModelTPLvlSet(lbl_1_bss_1E3C[no].mdlId, 0.0f);
        lbl_1_bss_1E3C[no].pos.x = -1000.0f;
        count = 0;
        base.x = lbl_1_bss_196C.areaPos[j / 4].x;
        base.z = lbl_1_bss_196C.areaPos[j / 4].z;
        do {
            pos.x = base.x + fn_1_3D04(lbl_1_bss_196C.areaSize.x);
            pos.y = -50.0f;
            pos.z = base.z + fn_1_3D04(lbl_1_bss_196C.areaSize.z);
            for (k = 35, hitF = 0; k < 113; k++) {
                dir.x = pos.x - lbl_1_bss_1E3C[k].pos.x;
                dir.z = pos.z - lbl_1_bss_1E3C[k].pos.z;
                dist = sqrt(dir.x * dir.x + dir.z * dir.z);
                if (dist < 60.0f) {
                    hitF = 1;
                    break;
                }
            }
            if (hitF == 0) {
                for (k = 0; k < 2; k++) {
                    dir.x = pos.x - lbl_1_bss_1C04[k].pos.x;
                    dir.z = pos.z - lbl_1_bss_1C04[k].pos.z;
                    dist = sqrt(dir.x * dir.x + dir.z * dir.z);
                    if (dist < 310.0f) {
                        hitF = 1;
                        break;
                    }
                }
            }
            if (hitF == 0) {
                for (k = 0; k < 2; k++) {
                    dir.x = edge[k][0] - edge[k][1];
                    dir.z = edge[k][2] - edge[k][3];
                    len = dir.x * dir.x + dir.z * dir.z;
                    dot = -1.0f * (dir.x * (edge[k][0] - pos.x) + dir.z * (edge[k][2] - pos.z));
                    t = (len) ? dot / len : 0.0f;
                    hit.x = dir.x * t + edge[k][0];
                    hit.z = dir.z * t + edge[k][2];
                    dir.x = pos.x - hit.x;
                    dir.z = pos.z - hit.z;
                    sgn.x = (0.0f != dir.x) ? ((dir.x > 0.0f) ? 1.0f : -1.0f) : normal[k].x;
                    sgn.z = (0.0f != dir.z) ? ((dir.z > 0.0f) ? 1.0f : -1.0f) : normal[k].z;
                    if (sgn.x != normal[k].x || sgn.z != normal[k].z) {
                        hitF = 1;
                        break;
                    }
                }
            }
            if (hitF == 0) {
                for (k = 2; k < 4; k++) {
                    dir.x = pos.x - edge[k][0];
                    dir.z = pos.z - edge[k][1];
                    dist = dir.x * dir.x + dir.z * dir.z;
                    if (dist < cornerDist2) {
                        hitF = 1;
                        break;
                    }
                }
            }
            if (hitF == 0) {
                break;
            }
        } while (count++ <= 1000);
        lbl_1_bss_1E3C[no].pos = pos;
        lbl_1_bss_1E3C[35].pos.x = 400.0f;
        lbl_1_bss_1E3C[35].pos.z = -10.0f;
        lbl_1_bss_1E3C[97].pos.x = -400.0f;
        lbl_1_bss_1E3C[97].pos.z = -400.0f;
        lbl_1_bss_1E3C[no].rot.x = 0.0f;
        lbl_1_bss_1E3C[no].rot.y = fn_1_3D04(360.0f);
        lbl_1_bss_1E3C[no].rot.z = 0.0f;
        lbl_1_bss_10[i].dispF = 1;
        lbl_1_bss_10[i].motNo = lbl_1_bss_10[i].motNoPrev = 0;
        lbl_1_bss_10[i].nearF[0] = -1;
        lbl_1_bss_10[i].nearF[1] = -1;
        lbl_1_bss_10[i].nearFPrev[0] = -1;
        lbl_1_bss_10[i].nearFPrev[1] = -1;
    }
}

void fn_1_A6C0(void)
{
    HuVecF pos[3] = { { 0.0f, 700.0f, 0.0f }, { -1200.0f, 500.0f, 0.0f }, { 1200.0f, 500.0f, 0.0f } };
    GXColor color[3] = { { 0x99, 0x99, 0x80, 0x00 }, { 0x80, 0x80, 0x66, 0x00 }, { 0x80, 0x80, 0x66, 0x00 } };
    s16 mdlNo[3] = { 3, 22, 23 };
    s16 type[3] = { 1, 2, 2 };
    M661_POINTLIGHT *light;
    s16 no;
    s16 i;
    s16 j;
    HU3D_MODEL *model;

    for (no = 0, i = 0; no < 3; no++, i++) {
        if (no != 0) {
            break;
        }
        light = &lbl_1_bss_1870[no];
        light->mdlId = lbl_1_bss_1E3C[mdlNo[i]].mdlId;
        light->unk08 = no;
        light->pos = pos[i];
        light->rot.x = 0.0f;
        light->rot.y = 0.0f;
        light->rot.z = 0.0f;
        light->dir.x = 0.0f;
        light->dir.y = -1.0f;
        light->dir.z = 0.0f;
        light->color = color[i];
        light->dist = light->pos.y;
        light->unk48 = 1.0f;
        light->unk4C = 90.0f;
        light->type = type[i];
        lbl_1_bss_1870[0].unk48 = 1.0f;
        lbl_1_bss_1870[1].unk48 = 0.9f;
        lbl_1_bss_1870[2].unk48 = 0.9f;
        lbl_1_bss_1870[0].unk4C = 40.0f;
        lbl_1_bss_1870[1].unk4C = 90.0f;
        lbl_1_bss_1870[2].unk4C = 90.0f;
        model = &Hu3DData[light->mdlId];
        light->lightId = Hu3DLLightCreateV(light->mdlId, &light->pos, &light->dir, &light->color);
        light->unk0A = model->LLightId[light->lightId];
        Hu3DLLightStaticSet(light->mdlId, light->lightId, 1);
        switch (light->type) {
            case 0:
                break;
            case 1:
                Hu3DLLightPointSet(light->mdlId, light->lightId, light->dist, light->unk48, 3);
                break;
            case 2:
                Hu3DLLightSpotSet(light->mdlId, light->lightId, light->unk4C, 2);
                break;
        }
        for (j = 0; j < 113; j++) {
            fn_1_3B54(lbl_1_bss_1E3C[j].mdlId, light->unk0A);
        }
    }
}

#define M661_ABS(x) (((x) > 0.0f) ? (x) : (-1.0f * (x)))

/* The opening: the leader takes the first player to his place and the camera moves back. */
s16 fn_1_AAB4(void)
{
    M661_MODEL *model;
    M661_PLAYER *player;
    s16 result = 0;
    s16 ret = 0;
    s16 i;
    float time;
    HuVecF pos[2] = { { -788.0f, 60.0f, -788.0f }, { 788.0f, 60.0f, -788.0f } };
    HuVecF center;
    HuVecF dir;
    float angle;

    player = &lbl_1_bss_1C04[0];
    model = &lbl_1_bss_1E3C[98];
    switch (lbl_1_bss_196C.unk08) {
        case 0:
            player->pos.x = 700.0f;
            player->pos.z = -700.0f;
            MgActorPosSet(lbl_1_bss_1960.player[0]->actor, &player->pos);
            model->pos.x = 500.0f;
            model->pos.z = -700.0f;
            fn_1_4EC4();
            if (lbl_1_bss_196C.unk0A++ > 60) {
                Hu3DMotionSet(model->mdlId, lbl_1_bss_10[63].motId[1]);
                Hu3DModelAttrSet(model->mdlId, HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(model->mdlId, 0.0f);
                Hu3DMotionSpeedSet(model->mdlId, 2.0f);
                fn_1_5020(0, 5, NULL);
                lbl_1_bss_196C.unk0A = 0;
                lbl_1_bss_196C.unk0C = -90.0f;
                lbl_1_bss_196C.unk08++;
            }
            break;
        case 1:
            model->pos.x += 10.0 * sin((M_PI * lbl_1_bss_196C.unk0C) / 180.0);
            model->pos.z += 10.0 * cos((M_PI * lbl_1_bss_196C.unk0C) / 180.0);
            model->rot.y = lbl_1_bss_196C.unk0C;
            player->comPos.x = model->pos.x;
            player->comPos.z = model->pos.z;
            player->comSpeed = 10.0f;
            player->comRadius = 10.1f;
            ret = fn_1_20E50(player, 1);
            if (ret != 0) {
                lbl_1_bss_196C.unk08++;
            }
            dir.x = M661_ABS(player->pos.x - model->pos.x);
            dir.z = M661_ABS(player->pos.z - model->pos.z);
            dir.x = player->pos.x - dir.x / 2.0f - 10.0f;
            dir.z = player->pos.z - dir.z / 2.0f;
            if (dir.x <= 0.0f && dir.x >= -250.0f) {
                Center.x = dir.x;
            }
            if (dir.x <= 0.0f) {
                Center.z = 700.0f + (38.0f + dir.z);
                center.x = Center.x - dir.x;
                center.z = Center.z - dir.z;
                angle = 180.0 * (atan2(center.x, center.z) / M_PI);
                CRot.y = angle;
            }
            if (player->pos.x <= -380.0f) {
                fn_1_2EA4(&lbl_1_bss_196C.unk0C, 20.0f, -90.0f, 0.0f);
            }
            if (player->pos.z >= 0.0f) {
                MgPlayerComStkOff(lbl_1_bss_1960.player[player->no]);
                player->comMoveMode = 0;
                player->pos.z = 0.0f;
                MgActorPosSet(lbl_1_bss_1960.player[0]->actor, &player->pos);
                lbl_1_bss_196C.unkA0 = 15.0f;
                lbl_1_bss_196C.unk08++;
            }
            break;
        case 2:
            model->pos.x += lbl_1_bss_196C.unkA0 * sin((M_PI * model->rot.y) / 180.0);
            model->pos.z += lbl_1_bss_196C.unkA0 * cos((M_PI * model->rot.y) / 180.0);
            if ((model->rot.y += 4.0f) >= 45.0f) {
                model->rot.y = 45.0f;
                lbl_1_bss_196C.unk84 = Center;
                lbl_1_bss_196C.unk90 = CRot;
                lbl_1_bss_196C.unk9C = CZoom;
                lbl_1_bss_196C.unk08++;
            }
            break;
        case 3:
            model->pos.x += lbl_1_bss_196C.unkA0 * sin((M_PI * model->rot.y) / 180.0);
            model->pos.z += lbl_1_bss_196C.unkA0 * cos((M_PI * model->rot.y) / 180.0);
            if (model->pos.z > 500.0f) {
                Hu3DMotionSet(model->mdlId, lbl_1_bss_10[63].motId[0]);
                Hu3DModelAttrSet(model->mdlId, HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(model->mdlId, 0.0f);
                Hu3DMotionSpeedSet(model->mdlId, 1.0f);
                M661_MOTSET(0, 1, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                lbl_1_bss_196C.unk08++;
            }
            break;
        case 4:
            model->pos.x += lbl_1_bss_196C.unkA0 * sin((M_PI * model->rot.y) / 180.0);
            model->pos.z += lbl_1_bss_196C.unkA0 * cos((M_PI * model->rot.y) / 180.0);
            if ((lbl_1_bss_196C.unkA0 -= 0.5f) <= 0.0f) {
                lbl_1_bss_196C.unkA0 = 0.0f;
            }
            time = 30.0f;
            ret = fn_1_2EA4(&lbl_1_bss_1960.player[0]->actor->rotY, time, 0.0f, 90.0f);
            if (lbl_1_bss_196C.unk0A == 0 && ret == 0) {
                M661_MOTSET(0, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                lbl_1_bss_196C.unk0A = 1;
            }
            time = 60.0f;
            ret = fn_1_2EA4(&Center.x, time, lbl_1_bss_196C.unk84.x, 0.0f);
            ret += fn_1_2EA4(&Center.y, time, lbl_1_bss_196C.unk84.y, 196.0f);
            ret += fn_1_2EA4(&Center.z, time, lbl_1_bss_196C.unk84.z, 38.0f);
            ret += fn_1_2EA4(&CRot.x, time, lbl_1_bss_196C.unk90.x, -47.9f);
            ret += fn_1_2EA4(&CRot.y, time, lbl_1_bss_196C.unk90.y, 0.0f);
            ret += fn_1_2EA4(&CRot.z, time, lbl_1_bss_196C.unk90.z, 0.0f);
            ret += fn_1_2EA4(&CZoom, time, lbl_1_bss_196C.unk9C, 4589.3f);
            if (ret == 0) {
                lbl_1_bss_196C.unk0A = 0;
                lbl_1_bss_196C.unk08++;
            }
            break;
        case 5:
            if (lbl_1_bss_196C.unk0A++ > 30) {
                M661_MOTSET(0, 4, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                M661_MOTSET(1, 4, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                fn_1_5020(1, 5, NULL);
                lbl_1_bss_196C.unk0A = 0;
                lbl_1_bss_196C.unk08++;
            }
            break;
        case 6:
            if ((lbl_1_bss_196C.unk10 += 0.025f) >= 1.0f) {
                lbl_1_bss_196C.unk10 = 1.0f;
                lbl_1_bss_196C.unk08++;
            }
            time = 35.0f;
            for (i = 35; i <= 97; i++) {
                model = &lbl_1_bss_1E3C[i];
                Hu3DModelTPLvlSet(model->mdlId, lbl_1_bss_196C.unk10);
                fn_1_2EA4(&model->pos.y, time, -50.0f, 50.0f);
            }
            break;
        case 7:
            if (lbl_1_bss_1D7C[0].time >= 43.9f) {
                lbl_1_bss_1D7C[0].curNo = lbl_1_bss_1D7C[0].curAttr = -1;
                lbl_1_bss_1D7C[1].curNo = lbl_1_bss_1D7C[1].curAttr = -1;
                lbl_1_bss_1D7C[0].no = 0;
                lbl_1_bss_1D7C[0].speed = 1.0f;
                lbl_1_bss_1D7C[0].time = 0.0f;
                lbl_1_bss_1D7C[0].attr = HU3D_MOTATTR_LOOP;
                lbl_1_bss_1D7C[0].attrReset = 0;
                lbl_1_bss_1D7C[1].no = 0;
                lbl_1_bss_1D7C[1].speed = 1.0f;
                lbl_1_bss_1D7C[1].time = 0.0f;
                lbl_1_bss_1D7C[1].attr = HU3D_MOTATTR_LOOP;
                lbl_1_bss_1D7C[1].attrReset = 0;
                lbl_1_bss_196C.unk08++;
            }
            break;
        case 8:
            result = 1;
            break;
    }
    fn_1_400C(&pos[0]);
    fn_1_400C(&pos[1]);
    return result;
}
