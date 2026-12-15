/* @@HEAD@@ */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#include "REL/m656DLL/m656.h"
#include "string.h"

#include "datadir_enum.h"

double cos(double x);
double sin(double x);

/* .bss comes out in reverse definition order */
M656_PLAYER *lbl_1_bss_AC[2];
M656_COURSE *lbl_1_bss_A4[2];
M656_METEO *lbl_1_bss_24[2][16];
M656_GOAL *lbl_1_bss_1C[2];
s16 lbl_1_bss_18;
s32 lbl_1_bss_10[2];
s32 lbl_1_bss_C;
u32 lbl_1_bss_8;

/* Camera bits of the two screen halves (.rodata 0x88, before fn_1_5050's constants) */
const s32 lbl_1_rodata_88[2] = { HU3D_CAM0, HU3D_CAM1 };

/* @@PART1@@ */
M656_PLAYER *fn_1_4F4C(s32 no)
{
    return lbl_1_bss_AC[no];
}

M656_METEO *fn_1_4F64(s16 courseNo, s32 itemNo)
{
    return lbl_1_bss_24[courseNo][itemNo];
}

M656_GOAL *fn_1_4F88(s16 no)
{
    return lbl_1_bss_1C[no];
}

void fn_1_4FA4(s16 *teamPlayer)
{
    s16 i;
    s16 j;
    s32 notFound;

    for (i = 0; i < 2; i++) {
        notFound = TRUE;
        for (j = 0; j < 4; j++) {
            if (i == GwPlayerConf[j].grpNo) {
                teamPlayer[i] = j;
                notFound = FALSE;
                break;
            }
        }
        if (notFound) {
            teamPlayer[0] = 0;
            teamPlayer[1] = 1;
            break;
        }
    }
}

void fn_1_5050(OMOBJ *obj)
{
    M656_WORK *work = obj->data;
    s16 courseNo = rand8() % 4;
    s16 teamPlayer[2];
    HU3D_LIGHTID lightId;
    s32 i;

    lbl_1_bss_18 = -1;
    lbl_1_bss_10[0] = lbl_1_bss_10[1] = 0;
    lbl_1_bss_C = 1;
    lbl_1_bss_8 = 0;
    work->streamNo = -1;
    work->seNo = -1;
    fn_1_4FA4(teamPlayer);
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    fn_1_16C(10, 2, fn_1_5780);
    fn_1_16C(10, 0x210, fn_1_5FF8);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_A4[i] = fn_1_16C(10, sizeof(M656_COURSE), fn_1_8B4C);
        lbl_1_bss_A4[i]->no = i;
        lbl_1_bss_A4[i]->courseNo = courseNo;
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_AC[i] = fn_1_16C(20, sizeof(M656_PLAYER), fn_1_6990);
        lbl_1_bss_AC[i]->no = i;
        lbl_1_bss_AC[i]->playerNo = teamPlayer[i];
        lbl_1_bss_AC[i]->side = i;
    }
    fn_1_20C(obj, fn_1_5338);
}

void fn_1_5338(OMOBJ *obj)
{
    M656_WORK *work = obj->data;

    if (work->streamNo == -1 && MgSeqModeGet() == 2) {
        work->streamNo = HuAudSStreamPlay(0x57);
        work->seNo = HuAudFXPlayPan(0x824, 0x40);
    }
    if (MgSeqModeGet() == 5) {
        fn_1_20C(obj, fn_1_53C4);
        return;
    }
}

/* @@PART2@@ */
/* .data 0x28-0x47C: CodeWarrior aligns every .data to 8, so this file's .data starts at 0x28, not 0x47C */
unsigned int lbl_1_data_28[5] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mario, 0x21),
    DATANUM(DATA_mariomot, 0x1A),
    DATANUM(DATA_mariomot, 0x06),
    0,
};

s32 lbl_1_data_3C[8] = {
    DATANUM(DATA_m656, 0x00),
    DATANUM(DATA_m656, 0x01),
    DATANUM(DATA_m656, 0x02),
    DATANUM(DATA_m656, 0x03),
    DATANUM(DATA_m656, 0x04),
    DATANUM(DATA_m656, 0x05),
    DATANUM(DATA_m656, 0x16),
    DATANUM(DATA_m656, 0x17),
};

float lbl_1_data_5C[8] = { 100.0f, 150.0f, 250.0f, 100.0f, 150.0f, 250.0f, 150.0f, 150.0f };

/* Four courses of 16 entries each, picked by the course number in the stage work */
M656_COURSEITEM lbl_1_data_7C[4][16] = {
    {
        { 0, { 1500.0f, 0.0f, 0.0f } },
        { 1, { 2200.0f, 150.0f, 0.0f } },
        { 5, { 2800.0f, 200.0f, -0.5f } },
        { 7, { 3300.0f, 300.0f, -1.0f } },
        { 2, { 4200.0f, 200.0f, 0.0f } },
        { 4, { 4800.0f, -100.0f, 1.0f } },
        { 1, { 5400.0f, 200.0f, 0.0f } },
        { 3, { 5750.0f, 0.0f, -1.0f } },
        { 5, { 6450.0f, 300.0f, 0.0f } },
        { 4, { 6800.0f, 100.0f, 0.0f } },
        { 6, { 7650.0f, -250.0f, 0.0f } },
        { 2, { 8500.0f, 400.0f, 0.0f } },
        { 1, { 8700.0f, -300.0f, 0.0f } },
        { 1, { 9450.0f, -300.0f, 1.5f } },
        { 5, { 10350.0f, 250.0f, 0.5f } },
        { 2, { 10350.0f, -250.0f, -0.5f } },
    },
    {
        { 0, { 1500.0f, 0.0f, 0.0f } },
        { 1, { 2200.0f, 150.0f, 0.0f } },
        { 5, { 2800.0f, 200.0f, -0.5f } },
        { 5, { 3600.0f, 300.0f, 0.0f } },
        { 2, { 4200.0f, -300.0f, 0.5f } },
        { 2, { 4950.0f, -200.0f, 0.0f } },
        { 1, { 5700.0f, 300.0f, 0.0f } },
        { 6, { 6200.0f, 200.0f, 0.0f } },
        { 2, { 6750.0f, -100.0f, 0.0f } },
        { 1, { 7200.0f, 300.0f, 0.0f } },
        { 5, { 8250.0f, -200.0f, 0.0f } },
        { 2, { 8500.0f, 400.0f, 0.0f } },
        { 3, { 8750.0f, 0.0f, 0.0f } },
        { 1, { 9450.0f, -300.0f, 1.5f } },
        { 5, { 10350.0f, 250.0f, 0.5f } },
        { 2, { 10350.0f, -250.0f, -0.5f } },
    },
    {
        { 0, { 1500.0f, 0.0f, 0.0f } },
        { 1, { 2200.0f, 150.0f, 0.0f } },
        { 5, { 2800.0f, 200.0f, -0.5f } },
        { 5, { 3600.0f, 300.0f, 0.0f } },
        { 7, { 4200.0f, -300.0f, 0.5f } },
        { 2, { 4950.0f, -200.0f, 0.0f } },
        { 1, { 5700.0f, 300.0f, -1.0f } },
        { 3, { 5750.0f, 0.0f, -1.0f } },
        { 7, { 6300.0f, 300.0f, -1.0f } },
        { 2, { 7200.0f, 200.0f, 0.0f } },
        { 4, { 7800.0f, -100.0f, 1.0f } },
        { 1, { 8400.0f, 200.0f, 0.0f } },
        { 5, { 8750.0f, 0.0f, -1.0f } },
        { 1, { 9450.0f, -300.0f, 1.5f } },
        { 5, { 10350.0f, 250.0f, 0.5f } },
        { 2, { 10350.0f, -250.0f, -0.5f } },
    },
    {
        { 0, { 1500.0f, 0.0f, 0.0f } },
        { 1, { 2200.0f, 150.0f, 0.0f } },
        { 5, { 2800.0f, 200.0f, -0.5f } },
        { 6, { 3200.0f, 200.0f, 0.0f } },
        { 2, { 3750.0f, -100.0f, 0.0f } },
        { 1, { 4200.0f, 300.0f, 0.0f } },
        { 5, { 5250.0f, -200.0f, 0.0f } },
        { 3, { 5750.0f, 0.0f, 0.0f } },
        { 5, { 6450.0f, 300.0f, 0.0f } },
        { 4, { 6800.0f, 100.0f, 0.0f } },
        { 6, { 7650.0f, -250.0f, 0.0f } },
        { 2, { 8500.0f, 400.0f, 0.0f } },
        { 1, { 8700.0f, -300.0f, 0.0f } },
        { 1, { 9450.0f, -300.0f, 1.5f } },
        { 5, { 10350.0f, 250.0f, 0.5f } },
        { 2, { 10350.0f, -250.0f, -0.5f } },
    },
};

void fn_1_5434(OMOBJ *obj);
void fn_1_5624(OMOBJ *obj);
void fn_1_56A0(OMOBJ *obj);
void fn_1_5724(OMOBJ *obj);
void fn_1_5D20(OMOBJ *obj);
void fn_1_5D70(OMOBJ *obj);
void fn_1_5F38(OMOBJ *obj);
void fn_1_65E0(OMOBJ *obj);
void fn_1_66D0(OMOBJ *obj);
void fn_1_6E4C(OMOBJ *obj);
void fn_1_6EA8(OMOBJ *obj);
void fn_1_7024(OMOBJ *obj);
void fn_1_7130(OMOBJ *obj);
void fn_1_78C8(OMOBJ *obj);
void fn_1_8424(OMOBJ *obj);
void fn_1_85F8(OMOBJ *obj);
void fn_1_8680(OMOBJ *obj);
void fn_1_8920(OMOBJ *obj);
void fn_1_89DC(OMOBJ *obj);
void fn_1_89F0(OMOBJ *obj);
void fn_1_8A94(OMOBJ *obj);
void fn_1_8B38(OMOBJ *obj);
void fn_1_8CBC(OMOBJ *obj);
void fn_1_8D64(OMOBJ *obj);
void fn_1_8E24(OMOBJ *obj);
void fn_1_90B0(OMOBJ *obj);
void fn_1_9100(OMOBJ *obj);
void fn_1_92E4(OMOBJ *obj);
void fn_1_9398(OMOBJ *obj);
void fn_1_94C8(OMOBJ *obj);
void fn_1_9558(OMOBJ *obj);

char *lbl_1_data_60C[20] = {
    "656submarine-meteoA",
    "656submarine-meteoB",
    "656submarine-meteoC",
    "656submarine-meteoD",
    "656submarine-meteoE",
    "656submarine-meteoF",
    "656submarine-meteoG",
    "656submarine-meteoH",
    "656submarine-meteoI",
    "656submarine-meteoJ",
    "656submarine-meteoK",
    "656submarine-meteoL",
    "656submarine-meteoM",
    "656submarine-meteoN",
    "656submarine-meteoO",
    "656submarine-meteoP",
    "656submarine-meteoQ",
    "656submarine-meteoR",
    "656submarine-meteoS",
    "656submarine-meteoT",
};

void fn_1_53C4(OMOBJ *obj)
{
    M656_WORK *work = obj->data;

    if (lbl_1_bss_10[0] != 0 || lbl_1_bss_10[1] != 0) {
        MgSeqModeNext();
        fn_1_20C(obj, fn_1_5434);
        return;
    }
}

void fn_1_5434(OMOBJ *obj)
{
    M656_WORK *work = obj->data;
    s32 winner[2] = { -1, -1 };
    s32 num = 0;
    s32 i;
    s32 playerNo;

    if (lbl_1_bss_10[0] != 0 && lbl_1_bss_10[1] != 0) {
        if (lbl_1_bss_C == 0) {
            lbl_1_bss_18 = rand8() % 2;
        }
    } else {
        lbl_1_bss_18 = (lbl_1_bss_10[0] != 0) ? 0 : 1;
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_18 == fn_1_4F4C(i)->side) {
            winner[num] = fn_1_4F4C(i)->charNo;
            playerNo = fn_1_4F4C(i)->playerNo;
            if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                GwPlayer[playerNo].mgCoinBonus = 10;
            }
            num++;
        }
    }
    MgSeqWinnerSet(winner[0], winner[1], -1, -1);
    if (work->streamNo != -1) {
        HuAudSStreamFadeOut(work->streamNo, 100);
    }
    if (work->seNo != -1) {
        HuAudFXFadeOut(work->seNo, 1000);
    }
    fn_1_20C(obj, fn_1_5624);
}

void fn_1_5624(OMOBJ *obj)
{
    M656_WORK *work = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_PREWIN) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        work->timer = 0;
        lbl_1_bss_8 = 1;
        fn_1_20C(obj, fn_1_56A0);
        return;
    }
}

void fn_1_56A0(OMOBJ *obj)
{
    M656_WORK *work = obj->data;

    if (work->timer++ >= 60) {
        work->timer = 0;
        WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
        lbl_1_bss_8 = 2;
        fn_1_20C(obj, fn_1_5724);
        return;
    }
}

void fn_1_5724(OMOBJ *obj)
{
    M656_WORK *work = obj->data;

    if (work->timer++ >= 60) {
        MgSeqModeNext();
        fn_1_20C(obj, NULL);
        return;
    }
}

void fn_1_5780(OMOBJ *obj)
{
    M656_CAMERA *work = obj->data;
    HuVecF eye;
    HuVecF target;
    HuVecF newUp;
    HuVecF dir;
    HuVecF up;
    float rotX;
    float rotY;
    float roll;

    Hu3DCameraCreate(HU3D_CAM0 | HU3D_CAM1);
    Hu3DCameraPerspectiveSet(HU3D_CAM0 | HU3D_CAM1, 45.0f, 20.0f, 15000.0f, 640.0f / 280.0f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 280.0f, 0.0f, 1.0f);
    Hu3DCameraViewportSet(HU3D_CAM1, 0.0f, 216.0f, 640.0f, 280.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 640, 224);
    Hu3DCameraScissorSet(HU3D_CAM1, 0, 256, 640, 224);
    rotX = rotY = roll = 0.0f;
    eye.x = 500.0 * (sin(rotY) * cos(rotX));
    eye.y = 500.0 * -sin(rotX);
    eye.z = 700.0 + 500.0 * (cos(rotY) * cos(rotX));
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 700.0f;
    up.x = sin(rotY) * sin(rotX);
    up.y = cos(rotX);
    up.z = cos(rotY) * sin(rotX);
    fn_1_4E0(&dir, &eye, &target);
    fn_1_518(&dir, &dir);
    newUp.x = up.x * (dir.x * dir.x + (1.0f - dir.x * dir.x) * cos(roll))
        + up.y * (dir.x * dir.y * (1.0 - cos(roll)) - dir.z * sin(roll))
        + up.z * (dir.x * dir.z * (1.0 - cos(roll)) + dir.y * sin(roll));
    newUp.y = up.y * (dir.y * dir.y + (1.0f - dir.y * dir.y) * cos(roll))
        + up.x * (dir.x * dir.y * (1.0 - cos(roll)) + dir.z * sin(roll))
        + up.z * (dir.y * dir.z * (1.0 - cos(roll)) - dir.x * sin(roll));
    newUp.z = up.z * (dir.z * dir.z + (1.0f - dir.z * dir.z) * cos(roll))
        + (up.x * (dir.x * dir.z * (1.0 - cos(roll)) - dir.y * sin(roll))
            + up.y * (dir.y * dir.z * (1.0 - cos(roll)) + dir.x * sin(roll)));
    fn_1_518(&newUp, &newUp);
    Hu3DCameraPosSetV(HU3D_CAM0, &eye, &newUp, &target);
    Hu3DCameraPosSetV(HU3D_CAM1, &eye, &newUp, &target);
    fn_1_20C(obj, fn_1_5D20);
}

void fn_1_5D20(OMOBJ *obj)
{
    M656_CAMERA *work = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_PREWIN) {
        fn_1_20C(obj, fn_1_5D70);
        return;
    }
}

void fn_1_5D70(OMOBJ *obj)
{
    M656_CAMERA *work = obj->data;
    HU3D_MOTIONID motId;
    HU3D_MODELID mdlId;

    if (lbl_1_bss_8 == 2) {
        work->unk0 = 0;
        Hu3DCameraPerspectiveSet(HU3D_CAM0 | HU3D_CAM1, 45.0f, 20.0f, 15000.0f, 1.3333334f);
        Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 640, 480);
        motId = Hu3DMotionCreate(HuDataSelHeapReadNum(DATANUM(DATA_m656, 0x0B), HU_MEMNUM_OVL, HEAP_MODEL));
        mdlId = Hu3DModelCameraCreate(motId, HU3D_CAM0);
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        Hu3DCameraMotionStart(mdlId, HU3D_CAM0);
        Hu3DCameraViewportSet(HU3D_CAM1, 0.0f, 480.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(HU3D_CAM1, 0, 480, 640, 480);
        fn_1_20C(obj, fn_1_5F38);
        return;
    }
}

void fn_1_5F38(OMOBJ *obj)
{
    M656_CAMERA *work = obj->data;
}

HU3D_MODELID fn_1_5F4C(int no)
{
    static HU3D_MODELID mdlId[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
    HU3D_MODELID result;

    if (mdlId[no] == -1) {
        result = mdlId[no] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3C[no], HU_MEMNUM_OVL, HEAP_MODEL));
    } else {
        result = Hu3DModelLink(mdlId[no]);
    }
    return result;
}

void fn_1_5FF8(OMOBJ *obj)
{
    M656_STAGE *work = obj->data;
    ANIMDATA *anim;
    HUSPRID sprId;
    HU3D_MOTIONID motId;
    HU3D_MOTIONID hookMotId;
    s32 i;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m656, 0x0A), HU_MEMNUM_OVL, HEAP_MODEL));
    work->sprGrpId = HuSprGrpCreate(11);
    HuSprGrpPosSet(work->sprGrpId, 0.0f, 240.0f);
    for (i = 0; i < 10; i++) {
        sprId = HuSprCreate(anim, 50, 0);
        HuSprGrpMemberSet(work->sprGrpId, i, sprId);
        HuSprPosSet(work->sprGrpId, i, (i * 64) + ((i >= 8) ? 32 : 0), 0.0f);
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m656, 0x09), HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprGrpMemberSet(work->sprGrpId, i, HuSprCreate(anim, 50, 0));
    HuSprPosSet(work->sprGrpId, 10, 496.0f, 0.0f);
    work->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m656, 0x0C), HU_MEMNUM_OVL, HEAP_MODEL));
    work->subMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m656, 0x0D), HU_MEMNUM_OVL, HEAP_MODEL));
    motId = Hu3DJointMotion(work->subMdlId, HuDataSelHeapReadNum(DATANUM(DATA_m656, 0x0E), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->subMdlId, motId);
    Hu3DModelAttrSet(work->subMdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(work->subMdlId, 0);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->subMdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(work->subMdlId, 0.0f);
    {
        HuVecF pos = { -100.0f, 8000.0f, 0.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowCreate(10.0f, 10.0f, 10000.0f);
        Hu3DShadowColSet(16, 16, 16);
        Hu3DShadowPosSet(&pos, &up, &target);
    }
    Hu3DShadowTPLvlSet(0.3f);
    Hu3DModelShadowMapSet(work->mdlId);
    work->hookMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m656, 0x11), HU_MEMNUM_OVL, HEAP_MODEL));
    hookMotId = Hu3DJointMotion(work->hookMdlId, HuDataSelHeapReadNum(DATANUM(DATA_m656, 0x13), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->hookMdlId, hookMotId);
    Hu3DMotionSpeedSet(work->hookMdlId, 0.0f);
    for (i = 0; i < 20; i++) {
        if (i == 0) {
            work->meteoMdlId[i] = fn_1_5F4C((rand8() % 100 > 50) ? 1 : 4);
        } else {
            work->meteoMdlId[i] = fn_1_5F4C(rand8() % 8);
        }
        Hu3DModelCameraSet(work->meteoMdlId[i], HU3D_CAM0);
        Hu3DModelAttrSet(work->meteoMdlId[i], HU3D_ATTR_DISPOFF);
        Hu3DModelHookSet(work->hookMdlId, lbl_1_data_60C[i], work->meteoMdlId[i]);
        work->meteoRotVel[i].x = (4.0f * frandf() - 2.0f) * 0.008726646259971648;
        work->meteoRotVel[i].y = (4.0f * frandf() - 2.0f) * 0.008726646259971648;
        work->meteoRotVel[i].z = (4.0f * frandf() - 2.0f) * 0.008726646259971648;
    }
    fn_1_20C(obj, fn_1_65E0);
}

void fn_1_65E0(OMOBJ *obj)
{
    M656_STAGE *work = obj->data;
    s32 i;

    if (lbl_1_bss_8 == 2) {
        for (i = 0; i < 11; i++) {
            HuSprAttrSet(work->sprGrpId, i, HUSPR_ATTR_DISPOFF);
        }
        Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(work->subMdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(work->subMdlId, 1.0f);
        for (i = 0; i < 20; i++) {
            Hu3DModelAttrReset(work->meteoMdlId[i], HU3D_ATTR_DISPOFF);
        }
        Hu3DMotionSpeedSet(work->hookMdlId, 1.0f);
        fn_1_20C(obj, fn_1_66D0);
        return;
    }
}

void fn_1_66D0(OMOBJ *obj)
{
    M656_STAGE *work = obj->data;
    s32 i;

    for (i = 0; i < 20; i++) {
        fn_1_4A8(&work->meteoRot[i], &work->meteoRot[i], &work->meteoRotVel[i]);
        Hu3DModelRotSet(work->meteoMdlId[i], (180.0f * work->meteoRot[i].x) / 3.141592653589793, (180.0f * work->meteoRot[i].y) / 3.141592653589793,
            (180.0f * work->meteoRot[i].z) / 3.141592653589793);
    }
}

s32 fn_1_67E8(M656_PLAYER *player)
{
    s32 result = -1;
    M656_METEO *meteo;
    s32 i;
    M656_SPHERE sphere;
    M656_SPHERE meteoSphere;
    M656_BOX box;
    M656_BOX meteoBox;

    sphere.pos = player->pos;
    sphere.radius = 75.0f;
    fn_1_24C8(&box, &sphere);
    for (i = 0; i < 16; i++) {
        meteo = fn_1_4F64(player->side, i);
        if (meteo->hitF == 0) {
            meteoSphere = meteo->sphere;
            fn_1_24C8(&meteoBox, &meteoSphere);
            if (fn_1_27C0(&box, &meteoBox) && fn_1_2BE8(&sphere, &meteoSphere) <= 0.0f) {
                result = i;
                break;
            }
        }
    }
    return result;
}

void fn_1_690C(M656_PLAYER *player, s16 motNo, float shift, u32 attr)
{
    if (player->motNo != motNo) {
        player->motNo = motNo;
        CharMotionShiftSet(player->charNo, player->obj->mtnId[player->motNo], 0.0f, shift, attr);
    }
}

void fn_1_6990(OMOBJ *obj)
{
    M656_PLAYER *work = obj->data;
    HU3D_MODELID mdlId;
    s32 i;
    ANIMDATA *anim;

    work->charNo = GwPlayerConf[work->playerNo].charNo;
    work->motNo = -1;
    work->state = 0;
    work->progress = 0.0f;
    fn_1_2E0(&work->comTarget, 0.0f, 0.0f, 0.0f);
    work->obj = omAddObjEx(lbl_1_bss_0, 101, 1, 5, 0, NULL);
    omSetStatBit(work->obj, 0x100);
    mdlId = work->obj->mdlId[0] = CharModelCreate(work->charNo, 4);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_88[work->side]);
    Hu3DModelLayerSet(mdlId, 7);
    for (i = 0; i < 5; i++) {
        work->obj->mtnId[i] = CharMotionCreate(work->charNo, lbl_1_data_28[i]);
    }
    CharMotionDataClose(work->charNo);
    fn_1_690C(work, 2, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(mdlId, -1000.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 90.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_88[work->side]);
    fn_1_2E0(&work->vel, 0.0f, 0.0f, 0.0f);
    if (work->side == 0) {
        work->hitMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m656, 0x06), HU_MEMNUM_OVL, HEAP_MODEL));
    } else {
        work->hitMdlId = Hu3DModelLink(fn_1_4F4C(0)->hitMdlId);
    }
    Hu3DModelAttrSet(work->hitMdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(work->hitMdlId, lbl_1_rodata_88[work->side]);
    Hu3DModelLayerSet(work->hitMdlId, 7);
    if (work->side == 0) {
        work->bgMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m656, 0x07), HU_MEMNUM_OVL, HEAP_MODEL));
    } else {
        work->bgMdlId = Hu3DModelLink(fn_1_4F4C(0)->bgMdlId);
    }
    Hu3DModelLayerSet(work->bgMdlId, 4);
    Hu3DModelCameraSet(work->bgMdlId, lbl_1_rodata_88[work->side]);
    Hu3DModelPosSet(work->bgMdlId, 0.0f, 0.0f, -600.0f);
    work->texScrId = Hu3DTexScrollCreate(work->bgMdlId, "RGBA8universe");
    anim = HuSprAnimRead(HuDataSelHeapReadNum(work->charNo + DATA_mgconst, HU_MEMNUM_OVL, HEAP_MODEL));
    work->sprGrpId = HuSprGrpCreate(1);
    HuSprGrpPosSet(work->sprGrpId, 0.0f, 240.0f);
    HuSprGrpMemberSet(work->sprGrpId, 0, HuSprCreate(anim, 50, 0));
    HuSprPosSet(work->sprGrpId, 0, 76.0f, (work->side == 0) ? -16 : 16);
    work->loseMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m656, 0x0F), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSpeedSet(work->loseMdlId, 0.0f);
    work->drawMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m656, 0x10), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSpeedSet(work->drawMdlId, 0.0f);
    fn_1_20C(obj, fn_1_6E4C);
}

void fn_1_6E4C(OMOBJ *obj)
{
    M656_PLAYER *work = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_FADEIN) {
        work->timer = 0;
        fn_1_20C(obj, fn_1_6EA8);
        return;
    }
}

void fn_1_6EA8(OMOBJ *obj)
{
    M656_PLAYER *work = obj->data;
    float t;

    t = work->timer / 240.0f;
    work->timer++;
    if (work->timer >= 240) {
        Hu3DModelPosSet(work->obj->mdlId[0], 0.0f, 0.0f, 0.0f);
        fn_1_690C(work, 1, 10.0f, HU3D_MOTATTR_LOOP);
        fn_1_20C(obj, fn_1_7024);
    } else {
        t *= 1000.0f;
        t = -(1000.0f - t);
        Hu3DModelPosSet(work->obj->mdlId[0], t, 0.0f, 0.0f);
    }
}

void fn_1_7024(OMOBJ *obj)
{
    M656_PLAYER *work = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        fn_1_690C(work, 2, 10.0f, HU3D_MOTATTR_LOOP);
        Hu3DTexScrollPosMoveSet(work->texScrId, -0.001f, 0.0f, 0.0f);
        work->state = 1;
        if (GwPlayerConf[work->playerNo].type != 0) {
            fn_1_20C(obj, fn_1_78C8);
            return;
        } else {
            fn_1_20C(obj, fn_1_7130);
            return;
        }
    }
}

void fn_1_7130(OMOBJ *obj)
{
    M656_PLAYER *work = obj->data;
    HuVecF stk = { 0.0f, 0.0f, 0.0f };
    HuVecF vel;
    HuVecF newVel;
    HuVecF pos2D;
    s32 hitNo;
    float pan;

    if (lbl_1_bss_8 == 2) {
        fn_1_20C(obj, fn_1_8680);
        return;
    }
    stk.x = HuPadStkX[GwPlayerConf[work->playerNo].padNo];
    if (stk.x < 30.0f && stk.x > -30.0f) {
        stk.x = 0.0f;
    }
    stk.y = HuPadStkY[GwPlayerConf[work->playerNo].padNo];
    if (stk.y < 30.0f && stk.y > -30.0f) {
        stk.y = 0.0f;
    }
    if (stk.x || stk.y) {
        fn_1_518(&stk, &stk);
        lbl_1_bss_C = 0;
    }
    fn_1_6F8(&vel, &stk, 0.5f);
    newVel.z = 0.0f;
    newVel.x = work->vel.x + vel.x;
    newVel.y = work->vel.y + vel.y;
    if (PSVECMag(&newVel) > 10.0f) {
        fn_1_518(&newVel, &newVel);
        fn_1_6F8(&newVel, &newVel, 10.0f);
    }
    work->vel.x = newVel.x;
    work->vel.y = newVel.y;
    vel.x = newVel.x;
    vel.y = newVel.y;
    Hu3DModelPosGet(work->obj->mdlId[0], &work->pos);
    work->pos.x += work->vel.x;
    work->pos.y += work->vel.y;
    if (work->pos.x > 940.0f || work->pos.x < -940.0f) {
        work->pos.x -= work->vel.x;
    }
    if (work->pos.y > 240.0f || work->pos.y < -240.0f) {
        work->pos.y -= work->vel.y;
    }
    Hu3DModelPosSetV(work->obj->mdlId[0], &work->pos);
    work->time += 1.0f;
    work->progress = work->time / 2350.0f;
    if (work->progress >= 1.0f) {
        work->progress = 1.0f;
    }
    HuSprPosSet(work->sprGrpId, 0, 76.0f + 415.0f * work->progress, (work->side == 0) ? -16 : 16);
    if (fn_1_4F88(work->side)->state == 1 && fn_1_4F88(work->side)->pos.x < work->pos.x) {
        work->state = 3;
        lbl_1_bss_10[work->side] = 1;
        fn_1_20C(obj, fn_1_85F8);
        return;
    }
    hitNo = fn_1_67E8(work);
    if (hitNo != -1) {
        fn_1_4F64(work->side, hitNo)->hitF = 1;
        work->state = 2;
        work->timer = 0;
        Hu3DTexScrollPosMoveSet(work->texScrId, 0.0f, 0.0f, 0.0f);
        Hu3DMotionTimeSet(work->hitMdlId, 0.0f);
        Hu3DModelAttrReset(work->hitMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(work->hitMdlId, &work->pos);
        omVibrate(work->playerNo, 20, 7, 3);
        Hu3D3Dto2D(&work->pos, lbl_1_rodata_88[work->side], &pos2D);
        pan = 64.0f * (pos2D.x / 576.0f);
        pan = (pan < 0.0f) ? 0.0f : ((pan > 64.0f) ? 64.0f : pan);
        pan += 32.0f;
        HuAudFXPlayPan(0x823, pan);
        CharFXPlay(work->charNo, 0x246);
        fn_1_20C(obj, fn_1_8424);
        return;
    }
}

void fn_1_78C8(OMOBJ *obj)
{
    M656_PLAYER *work = obj->data;
    HuVecF stk = { 0.0f, 0.0f, 0.0f };
    HuVecF vel;
    HuVecF newVel;
    float comSpeed[4] = { 0.2f, 0.4f, 0.6f, 0.8f };
    s32 minDist = 99999;
    M656_METEO *target = NULL;
    M656_METEO *meteo;
    s32 i;
    float dist;
    M656_SPHERE sphere;
    M656_SPHERE meteoSphere;
    s32 hitNo;
    float pan;
    float len;

    if (lbl_1_bss_8 == 2) {
        fn_1_20C(obj, fn_1_8680);
        return;
    }
    sphere.pos = work->pos;
    sphere.radius = 75.0f;
    for (i = 0; i < 16; i++) {
        meteo = fn_1_4F64(work->side, i);
        meteoSphere = meteo->sphere;
        if (meteo->hitF != 0) {
            continue;
        }
        if (meteo->pos.x > 940.0f + meteoSphere.radius) {
            continue;
        }
        if (meteo->pos.x < -(940.0f + meteoSphere.radius)) {
            continue;
        }
        dist = fn_1_2C8C(&sphere, &meteoSphere);
        if (dist < minDist) {
            minDist = dist;
            target = meteo;
        }
    }
    if (fn_1_4F88(work->side)->state == 1) {
        stk.x = comSpeed[GwPlayerConf[work->playerNo].comDif];
    } else {
        if (target) {
            M656_SPHERE targetSphere;
            float avoidRange[4] = { 200.0f, 250.0f, 300.0f, 320.0f };
            M656_METEO *nearMeteo = target;
            sphere.radius = avoidRange[GwPlayerConf[work->playerNo].comDif];
            targetSphere = nearMeteo->sphere;
            targetSphere.radius *= 1.5f;
            if (fn_1_2C8C(&sphere, &targetSphere) <= 1.0f) {
                HuVecF up = { 0.0f, 1.0f, 0.0f };
                HuVecF down = { 0.0f, -1.0f, 0.0f };
                HuVecF dir;
                fn_1_4E0(&dir, &work->pos, &nearMeteo->pos);
                fn_1_518(&dir, &dir);
                if (nearMeteo->pos.y > 0.0f) {
                    fn_1_4A8(&dir, &dir, &down);
                } else {
                    fn_1_4A8(&dir, &dir, &up);
                }
                fn_1_518(&dir, &dir);
                stk.x = dir.x * comSpeed[GwPlayerConf[work->playerNo].comDif];
                stk.y = dir.y * comSpeed[GwPlayerConf[work->playerNo].comDif];
                goto move;
            }
        }
        {
            HuVecF comTarget;
            HuVecF dir;
            comTarget = work->comTarget;
            fn_1_4E0(&dir, &comTarget, &work->pos);
            len = fn_1_518(&dir, &dir);
            if (len < 100.0f) {
                work->comTarget.x = 2.0f * (940.0f * frandf()) - 940.0f;
                work->comTarget.y = 2.0f * (240.0f * frandf()) - 240.0f;
            }
            stk.x = dir.x * (1.0f - comSpeed[GwPlayerConf[work->playerNo].comDif]);
            stk.y = dir.y * (1.0f - comSpeed[GwPlayerConf[work->playerNo].comDif]);
        }
    }
move:
    if (stk.x || stk.y) {
        lbl_1_bss_C = 0;
    }
    fn_1_6F8(&vel, &stk, 0.5f);
    newVel.z = 0.0f;
    newVel.x = work->vel.x + vel.x;
    newVel.y = work->vel.y + vel.y;
    if (PSVECMag(&newVel) > 10.0f) {
        fn_1_518(&newVel, &newVel);
        fn_1_6F8(&newVel, &newVel, 10.0f);
    }
    work->vel.x = newVel.x;
    work->vel.y = newVel.y;
    vel.x = newVel.x;
    vel.y = newVel.y;
    Hu3DModelPosGet(work->obj->mdlId[0], &work->pos);
    work->pos.x += work->vel.x;
    work->pos.y += work->vel.y;
    if (work->pos.x > 940.0f || work->pos.x < -940.0f) {
        work->pos.x -= work->vel.x;
    }
    if (work->pos.y > 240.0f || work->pos.y < -240.0f) {
        work->pos.y -= work->vel.y;
    }
    Hu3DModelPosSetV(work->obj->mdlId[0], &work->pos);
    work->time += 1.0f;
    work->progress = work->time / 2350.0f;
    if (work->progress >= 1.0f) {
        work->progress = 1.0f;
    }
    HuSprPosSet(work->sprGrpId, 0, 76.0f + 415.0f * work->progress, (work->side == 0) ? -16 : 16);
    if (fn_1_4F88(work->side)->state == 1 && fn_1_4F88(work->side)->pos.x < work->pos.x) {
        work->state = 3;
        lbl_1_bss_10[work->side] = 1;
        fn_1_20C(obj, fn_1_85F8);
        return;
    }
    hitNo = fn_1_67E8(work);
    if (hitNo != -1) {
        HuVecF pos2D;
        fn_1_4F64(work->side, hitNo)->hitF = 1;
        work->state = 2;
        work->timer = 0;
        Hu3DTexScrollPosMoveSet(work->texScrId, 0.0f, 0.0f, 0.0f);
        Hu3DMotionTimeSet(work->hitMdlId, 0.0f);
        Hu3DModelAttrReset(work->hitMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(work->hitMdlId, &work->pos);
        omVibrate(work->playerNo, 20, 7, 3);
        Hu3D3Dto2D(&work->pos, lbl_1_rodata_88[work->side], &pos2D);
        pan = 64.0f * (pos2D.x / 576.0f);
        pan = (pan < 0.0f) ? 0.0f : ((pan > 64.0f) ? 64.0f : pan);
        pan += 32.0f;
        HuAudFXPlayPan(0x823, pan);
        CharFXPlay(work->charNo, 0x246);
        fn_1_20C(obj, fn_1_8424);
        return;
    }
}

void fn_1_8424(OMOBJ *obj)
{
    M656_PLAYER *work = obj->data;
    float rotZ;

    if (lbl_1_bss_8 == 2) {
        fn_1_20C(obj, fn_1_8680);
        return;
    }
    rotZ = (1.0f / 120.0f) * (120 - work->timer);
    rotZ *= 1080.0f;
    Hu3DModelRotSet(work->obj->mdlId[0], 0.0f, 90.0f, rotZ);
    if (work->timer++ >= 120) {
        Hu3DModelRotSet(work->obj->mdlId[0], 0.0f, 90.0f, 0.0f);
        work->state = 1;
        Hu3DTexScrollPosMoveSet(work->texScrId, -0.001f, 0.0f, 0.0f);
        fn_1_2E0(&work->vel, 0.0f, 0.0f, 0.0f);
        if (GwPlayerConf[work->playerNo].type != 0) {
            fn_1_20C(obj, fn_1_78C8);
            return;
        } else {
            fn_1_20C(obj, fn_1_7130);
            return;
        }
    }
}

void fn_1_85F8(OMOBJ *obj)
{
    M656_PLAYER *work = obj->data;

    if (lbl_1_bss_8 == 2) {
        fn_1_20C(obj, fn_1_8680);
        return;
    }
    work->pos.x += 10.0f;
    Hu3DModelPosSetV(work->obj->mdlId[0], &work->pos);
}

void fn_1_8680(OMOBJ *obj)
{
    M656_PLAYER *work = obj->data;

    HuSprAttrSet(work->sprGrpId, 0, HUSPR_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->bgMdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(work->obj->mdlId[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(work->obj->mdlId[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(work->obj->mdlId[0], HU3D_CAM0);
    Hu3DModelCameraSet(work->hitMdlId, HU3D_CAM0);
    Hu3DModelAttrSet(work->hitMdlId, HU3D_ATTR_DISPOFF);
    if (lbl_1_bss_18 == -1) {
        fn_1_690C(work, 2, 0.0f, HU3D_MOTATTR_NONE);
        work->timer = 0;
        Hu3DMotionSpeedSet(work->drawMdlId, 1.0f);
        if (work->side == 0) {
            Hu3DModelHookSet(work->drawMdlId, "656submarine-drawPC01", work->obj->mdlId[0]);
            fn_1_20C(obj, fn_1_8A94);
        } else {
            Hu3DModelHookSet(work->drawMdlId, "656submarine-drawPC02", work->obj->mdlId[0]);
            fn_1_20C(obj, NULL);
        }
    } else if (lbl_1_bss_18 == work->side) {
        fn_1_690C(work, 0, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowSet(work->obj->mdlId[0]);
        fn_1_20C(obj, fn_1_8920);
    } else {
        Hu3DMotionSpeedSet(work->loseMdlId, 1.0f);
        Hu3DModelHookSet(work->loseMdlId, "656submarine-losePC", work->obj->mdlId[0]);
        work->timer = 0;
        fn_1_20C(obj, fn_1_89F0);
    }
}

void fn_1_8920(OMOBJ *obj)
{
    M656_PLAYER *work = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_WINNER) {
        if (lbl_1_bss_18 == work->side) {
            fn_1_690C(work, 3, 4.0f, HU3D_MOTATTR_NONE);
        }
        fn_1_20C(obj, fn_1_89DC);
        return;
    }
}

void fn_1_89DC(OMOBJ *obj)
{
    M656_PLAYER *work = obj->data;
}

void fn_1_89F0(OMOBJ *obj)
{
    M656_PLAYER *work = obj->data;

    if (work->timer++ == 120) {
        HuVecF pos = { 830.5958f, -133.321f, -3667.3f };
        Hu3DMotionTimeSet(work->hitMdlId, 0.0f);
        Hu3DModelAttrReset(work->hitMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(work->hitMdlId, &pos);
        fn_1_20C(obj, NULL);
        return;
    }
}

void fn_1_8A94(OMOBJ *obj)
{
    M656_PLAYER *work = obj->data;

    if (work->timer++ == 120) {
        HuVecF pos = { -108.0f, 150.0f, -2260.0f };
        Hu3DMotionTimeSet(work->hitMdlId, 0.0f);
        Hu3DModelAttrReset(work->hitMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(work->hitMdlId, &pos);
        fn_1_20C(obj, NULL);
        return;
    }
}

void fn_1_8B38(OMOBJ *obj)
{
    M656_COURSE *work = obj->data;
}

void fn_1_8B4C(OMOBJ *obj)
{
    M656_COURSE *work = obj->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        lbl_1_bss_24[work->no][i] = fn_1_16C(10, sizeof(M656_METEO), fn_1_8E24);
        lbl_1_bss_24[work->no][i]->side = work->no;
        lbl_1_bss_24[work->no][i]->no = i;
        lbl_1_bss_24[work->no][i]->data = &lbl_1_data_7C[work->courseNo][i];
    }
    lbl_1_bss_1C[work->no] = fn_1_16C(10, sizeof(M656_GOAL), fn_1_9398);
    lbl_1_bss_1C[work->no]->side = work->no;
    fn_1_20C(obj, fn_1_8CBC);
}

void fn_1_8CBC(OMOBJ *obj)
{
    M656_COURSE *work = obj->data;

    if (fn_1_4F4C(work->no)->progress >= 1.0f) {
        fn_1_4F88(work->no)->state = 1;
        fn_1_20C(obj, fn_1_8D64);
        return;
    }
}

void fn_1_8D64(OMOBJ *obj)
{
    M656_COURSE *work = obj->data;
}

HU3D_MODELID fn_1_8D78(int no)
{
    static HU3D_MODELID mdlId[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
    HU3D_MODELID result;

    if (mdlId[no] == -1) {
        result = mdlId[no] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3C[no], HU_MEMNUM_OVL, HEAP_MODEL));
    } else {
        result = Hu3DModelLink(mdlId[no]);
    }
    return result;
}

void fn_1_8E24(OMOBJ *obj)
{
    M656_METEO *work = obj->data;

    work->hitF = 0;
    work->mdlId = fn_1_8D78(work->data->type);
    Hu3DModelCameraSet(work->mdlId, lbl_1_rodata_88[work->side]);
    work->pos.x = work->data->pos.x;
    work->pos.y = work->data->pos.y;
    work->pos.z = 0.0f;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    work->sphere.pos = work->pos;
    work->sphere.radius = lbl_1_data_5C[work->data->type];
    if (work->side == 0) {
        work->axis.x = 2.0f * frandf() - 1.0f;
        work->axis.y = 2.0f * frandf() - 1.0f;
        work->axis.z = 2.0f * frandf() - 1.0f;
        fn_1_518(&work->axis, &work->axis);
        work->rotSpeed = (6.0f * frandf() - 3.0f) * 0.008726646259971648;
    } else {
        work->axis = fn_1_4F64(0, work->no)->axis;
        work->rotSpeed = fn_1_4F64(0, work->no)->rotSpeed;
    }
    fn_1_20C(obj, fn_1_90B0);
}

void fn_1_90B0(OMOBJ *obj)
{
    M656_METEO *work = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        fn_1_20C(obj, fn_1_9100);
        return;
    }
}

void fn_1_9100(OMOBJ *obj)
{
    M656_METEO *work = obj->data;
    Mtx mtx;
    Quaternion quat;
    HuVecF rot;

    if (lbl_1_bss_8 == 2) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_20C(obj, NULL);
        return;
    }
    if (fn_1_4F4C(work->side)->state == 1) {
        work->pos.x -= 5.0f;
    }
    if (work->pos.x <= 1500.0f) {
        work->rotAngle += work->rotSpeed;
        C_QUATRotAxisRad(&quat, &work->axis, work->rotAngle);
        PSMTXQuat(mtx, &quat);
        Hu3DMtxRotGet(mtx, &rot);
        Hu3DModelRotSet(work->mdlId, rot.x, rot.y, rot.z);
        if (fn_1_4F4C(work->side)->state == 1) {
            work->pos.y += work->data->pos.z;
        }
    }
    work->sphere.pos = work->pos;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->hitF == 1) {
        fn_1_4E0(&work->vel, &work->pos, &fn_1_4F4C(work->side)->pos);
        fn_1_518(&work->vel, &work->vel);
        fn_1_6F8(&work->vel, &work->vel, 20.0f);
        work->timer = 0;
        fn_1_20C(obj, fn_1_92E4);
        return;
    }
}

void fn_1_92E4(OMOBJ *obj)
{
    M656_METEO *work = obj->data;

    if (lbl_1_bss_8 == 2) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_20C(obj, NULL);
        return;
    }
    fn_1_4A8(&work->pos, &work->pos, &work->vel);
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->timer++ >= 120) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_20C(obj, NULL);
        return;
    }
}

void fn_1_9398(OMOBJ *obj)
{
    M656_GOAL *work = obj->data;

    work->rotX = 0.0f;
    work->state = 0;
    fn_1_2E0(&work->pos, 1500.0f, 0.0f, 0.0f);
    work->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m656, 0x14), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(work->mdlId, lbl_1_rodata_88[work->side]);
    Hu3DModelRotSet(work->mdlId, work->rotX, 0.0f, 0.0f);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelScaleSet(work->mdlId, 1.3f, 1.3f, 1.3f);
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    fn_1_20C(obj, fn_1_94C8);
}

void fn_1_94C8(OMOBJ *obj)
{
    M656_GOAL *work = obj->data;

    if (lbl_1_bss_8 == 2) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_20C(obj, NULL);
        return;
    }
    if (work->state != 0) {
        Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_20C(obj, fn_1_9558);
        return;
    }
}

void fn_1_9558(OMOBJ *obj)
{
    M656_GOAL *work = obj->data;

    if (lbl_1_bss_8 == 2) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_20C(obj, NULL);
        return;
    }
    work->pos.x -= 5.0f;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    work->rotX += 1.0f;
    Hu3DModelRotSet(work->mdlId, work->rotX, 0.0f, 0.0f);
}
/* @@END@@ */
