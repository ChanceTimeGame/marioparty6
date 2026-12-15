/* @@HEAD@@ */
/* Provisional HEAD (part 2): part 1 owns the real one. */
/* Retail file 3 (0x4F4C-) has no sqrtf statics in .rodata: keep include/math.h out */
#define _MATH_H
#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "dolphin.h"

#include "datadir_enum.h"

double cos(double x);
double sin(double x);
float frandf(void);

/* The game object's work (fn_1_5050) (size 0xC) */
typedef struct M656Work_s {
    s32 timer; /* 0x00 */
    s16 streamNo; /* 0x04 */
    s32 seNo; /* 0x08 */
} M656_WORK;

/* A sphere (size 0x10) */
typedef struct M656Sphere_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M656_SPHERE;

/* An axis-aligned box (size 0x18) */
typedef struct M656Box_s {
    HuVecF min; /* 0x00 */
    HuVecF max; /* 0x0C */
} M656_BOX;

/* A player's submarine (fn_1_6990) (size 0x60) */
typedef struct M656Player_s {
    OMOBJ *obj; /* 0x00 */
    s16 no; /* 0x04 */
    s16 charNo; /* 0x06 */
    s16 side; /* 0x08: screen half, 0 top, 1 bottom */
    s16 playerNo; /* 0x0A */
    s16 motNo; /* 0x0C */
    s32 timer; /* 0x10 */
    HuVecF vel; /* 0x14 */
    HuVecF pos; /* 0x20 */
    u8 unk2C[0xC]; /* 0x2C */
    HU3D_MODELID bgMdlId; /* 0x38 */
    HU3D_TEXSCRID texScrId; /* 0x3A */
    s16 state; /* 0x3C: 0 waiting, 1 moving, 2 hit, 3 goal */
    HUSPR_GROUPID sprGrpId; /* 0x3E */
    float time; /* 0x40 */
    float progress; /* 0x44 */
    HU3D_MODELID loseMdlId; /* 0x48 */
    HU3D_MODELID drawMdlId; /* 0x4A */
    u8 unk4C[4]; /* 0x4C */
    HU3D_MODELID hitMdlId; /* 0x50 */
    HuVecF comTarget; /* 0x54 */
} M656_PLAYER;

/* A meteor's start data (lbl_1_data_7C) (size 0x10) */
typedef struct M656MeteoData_s {
    s16 type; /* 0x00 */
    float x; /* 0x04 */
    float y; /* 0x08 */
    float velY; /* 0x0C */
} M656_METEODATA;

/* A meteor (fn_1_8E24) (size 0x50) */
typedef struct M656Meteo_s {
    s16 no; /* 0x00 */
    s16 side; /* 0x02 */
    M656_METEODATA *data; /* 0x04 */
    u8 unk8[4]; /* 0x08 */
    HuVecF pos; /* 0x0C */
    HuVecF vel; /* 0x18 */
    HU3D_MODELID mdlId; /* 0x24 */
    M656_SPHERE sphere; /* 0x28 */
    s16 hitF; /* 0x38 */
    s16 timer; /* 0x3A */
    HuVecF axis; /* 0x3C */
    float rotSpeed; /* 0x48 */
    float rotAngle; /* 0x4C */
} M656_METEO;

/* The goal (fn_1_9398) (size 0x18) */
typedef struct M656Goal_s {
    s16 side; /* 0x00 */
    HU3D_MODELID mdlId; /* 0x02 */
    float rotX; /* 0x04 */
    s16 state; /* 0x08 */
    HuVecF pos; /* 0x0C */
} M656_GOAL;

/* A screen half's meteor spawner (fn_1_8B4C) (size 0x4) */
typedef struct M656Side_s {
    s16 side; /* 0x00 */
    s16 pattern; /* 0x02 */
} M656_SIDE;

/* The background (fn_1_5FF8) (size 0x210) */
typedef struct M656Stage_s {
    HUSPR_GROUPID sprGrpId; /* 0x00 */
    HU3D_MODELID mdlId; /* 0x02 */
    HU3D_MODELID subMdlId; /* 0x04 */
    HU3D_MODELID meteoMdlId[20]; /* 0x06 */
    HU3D_MODELID hookMdlId; /* 0x2E */
    HuVecF meteoRot[20]; /* 0x30 */
    HuVecF meteoRotVel[20]; /* 0x120 */
} M656_STAGE;

/* fn_1_5780's work (size 0x2) */
typedef struct M656Camera_s {
    s16 unk0; /* 0x00 */
} M656_CAMERA;

/* .bss comes out in reverse definition order */
M656_PLAYER *lbl_1_bss_AC[2];
M656_SIDE *lbl_1_bss_A4[2];
M656_METEO *lbl_1_bss_24[2][16];
M656_GOAL *lbl_1_bss_1C[2];
s16 lbl_1_bss_18;
s32 lbl_1_bss_10[2];
s32 lbl_1_bss_C;
u32 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_0;

const s32 lbl_1_rodata_88[2] = { HU3D_CAM0, HU3D_CAM1 };

void *fn_1_16C(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_20C(OMOBJ *obj, OMOBJ_FUNC func);
void fn_1_2E0(HuVecF *vec, float x, float y, float z);
void fn_1_4A8(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_4E0(HuVecF *out, HuVecF *a, HuVecF *b);
float fn_1_518(HuVecF *out, HuVecF *in);
void fn_1_6F8(HuVecF *out, HuVecF *in, float scale);
void fn_1_24C8(M656_BOX *out, M656_SPHERE *in);
BOOL fn_1_27C0(M656_BOX *a, M656_BOX *b);
float fn_1_2BE8(M656_SPHERE *a, M656_SPHERE *b);
float fn_1_2C8C(M656_SPHERE *a, M656_SPHERE *b);

/* @@PART1@@ */
/* Provisional copies of part 1's getters (CodeWarrior inlines them into part 2). */
M656_PLAYER *fn_1_4F4C(s32 side)
{
    return lbl_1_bss_AC[side];
}

M656_METEO *fn_1_4F64(s16 side, s32 no)
{
    return lbl_1_bss_24[side][no];
}

M656_GOAL *fn_1_4F88(s16 side)
{
    return lbl_1_bss_1C[side];
}

void fn_1_5338(OMOBJ *obj);

/* Scoring stub: pools fn_1_5050's float constants first, as retail does */
void fn_1_5050(OMOBJ *obj)
{
    Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
}

/* @@PART2@@ */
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

/* Data used only by part 2 (part 1's HEAD or setup file may own these) */
unsigned int lbl_1_data_28[5] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mario, 0x21),
    DATANUM(DATA_mariomot, 0x1A),
    DATANUM(DATA_mariomot, 0x06),
    0,
};

unsigned int lbl_1_data_3C[8] = {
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

M656_METEODATA lbl_1_data_7C[4][16] = {
    {
        { 0, 1500.0f, 0.0f, 0.0f },
        { 1, 2200.0f, 150.0f, 0.0f },
        { 5, 2800.0f, 200.0f, -0.5f },
        { 7, 3300.0f, 300.0f, -1.0f },
        { 2, 4200.0f, 200.0f, 0.0f },
        { 4, 4800.0f, -100.0f, 1.0f },
        { 1, 5400.0f, 200.0f, 0.0f },
        { 3, 5750.0f, 0.0f, -1.0f },
        { 5, 6450.0f, 300.0f, 0.0f },
        { 4, 6800.0f, 100.0f, 0.0f },
        { 6, 7650.0f, -250.0f, 0.0f },
        { 2, 8500.0f, 400.0f, 0.0f },
        { 1, 8700.0f, -300.0f, 0.0f },
        { 1, 9450.0f, -300.0f, 1.5f },
        { 5, 10350.0f, 250.0f, 0.5f },
        { 2, 10350.0f, -250.0f, -0.5f },
    },
    {
        { 0, 1500.0f, 0.0f, 0.0f },
        { 1, 2200.0f, 150.0f, 0.0f },
        { 5, 2800.0f, 200.0f, -0.5f },
        { 5, 3600.0f, 300.0f, 0.0f },
        { 2, 4200.0f, -300.0f, 0.5f },
        { 2, 4950.0f, -200.0f, 0.0f },
        { 1, 5700.0f, 300.0f, 0.0f },
        { 6, 6200.0f, 200.0f, 0.0f },
        { 2, 6750.0f, -100.0f, 0.0f },
        { 1, 7200.0f, 300.0f, 0.0f },
        { 5, 8250.0f, -200.0f, 0.0f },
        { 2, 8500.0f, 400.0f, 0.0f },
        { 3, 8750.0f, 0.0f, 0.0f },
        { 1, 9450.0f, -300.0f, 1.5f },
        { 5, 10350.0f, 250.0f, 0.5f },
        { 2, 10350.0f, -250.0f, -0.5f },
    },
    {
        { 0, 1500.0f, 0.0f, 0.0f },
        { 1, 2200.0f, 150.0f, 0.0f },
        { 5, 2800.0f, 200.0f, -0.5f },
        { 5, 3600.0f, 300.0f, 0.0f },
        { 7, 4200.0f, -300.0f, 0.5f },
        { 2, 4950.0f, -200.0f, 0.0f },
        { 1, 5700.0f, 300.0f, -1.0f },
        { 3, 5750.0f, 0.0f, -1.0f },
        { 7, 6300.0f, 300.0f, -1.0f },
        { 2, 7200.0f, 200.0f, 0.0f },
        { 4, 7800.0f, -100.0f, 1.0f },
        { 1, 8400.0f, 200.0f, 0.0f },
        { 5, 8750.0f, 0.0f, -1.0f },
        { 1, 9450.0f, -300.0f, 1.5f },
        { 5, 10350.0f, 250.0f, 0.5f },
        { 2, 10350.0f, -250.0f, -0.5f },
    },
    {
        { 0, 1500.0f, 0.0f, 0.0f },
        { 1, 2200.0f, 150.0f, 0.0f },
        { 5, 2800.0f, 200.0f, -0.5f },
        { 6, 3200.0f, 200.0f, 0.0f },
        { 2, 3750.0f, -100.0f, 0.0f },
        { 1, 4200.0f, 300.0f, 0.0f },
        { 5, 5250.0f, -200.0f, 0.0f },
        { 3, 5750.0f, 0.0f, 0.0f },
        { 5, 6450.0f, 300.0f, 0.0f },
        { 4, 6800.0f, 100.0f, 0.0f },
        { 6, 7650.0f, -250.0f, 0.0f },
        { 2, 8500.0f, 400.0f, 0.0f },
        { 1, 8700.0f, -300.0f, 0.0f },
        { 1, 9450.0f, -300.0f, 1.5f },
        { 5, 10350.0f, 250.0f, 0.5f },
        { 2, 10350.0f, -250.0f, -0.5f },
    },
};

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
    M656_SIDE *work = obj->data;
}

void fn_1_8B4C(OMOBJ *obj)
{
    M656_SIDE *work = obj->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        lbl_1_bss_24[work->side][i] = fn_1_16C(10, sizeof(M656_METEO), fn_1_8E24);
        lbl_1_bss_24[work->side][i]->side = work->side;
        lbl_1_bss_24[work->side][i]->no = i;
        lbl_1_bss_24[work->side][i]->data = &lbl_1_data_7C[work->pattern][i];
    }
    lbl_1_bss_1C[work->side] = fn_1_16C(10, sizeof(M656_GOAL), fn_1_9398);
    lbl_1_bss_1C[work->side]->side = work->side;
    fn_1_20C(obj, fn_1_8CBC);
}

void fn_1_8CBC(OMOBJ *obj)
{
    M656_SIDE *work = obj->data;

    if (fn_1_4F4C(work->side)->progress >= 1.0f) {
        fn_1_4F88(work->side)->state = 1;
        fn_1_20C(obj, fn_1_8D64);
        return;
    }
}

void fn_1_8D64(OMOBJ *obj)
{
    M656_SIDE *work = obj->data;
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
    work->pos.x = work->data->x;
    work->pos.y = work->data->y;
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
            work->pos.y += work->data->velY;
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
/* Scoring stubs for part 1's out-of-file helpers (defined last so nothing inlines them) */
void *fn_1_16C(int prio, u32 size, OMOBJ_FUNC func) { return NULL; }
void fn_1_20C(OMOBJ *obj, OMOBJ_FUNC func) { obj->objFunc = func; }
void fn_1_2E0(HuVecF *vec, float x, float y, float z) { }
void fn_1_4A8(HuVecF *out, HuVecF *a, HuVecF *b) { }
void fn_1_4E0(HuVecF *out, HuVecF *a, HuVecF *b) { }
float fn_1_518(HuVecF *out, HuVecF *in) { return 0.0f; }
void fn_1_6F8(HuVecF *out, HuVecF *in, float scale) { }
void fn_1_24C8(M656_BOX *out, M656_SPHERE *in) { }
BOOL fn_1_27C0(M656_BOX *a, M656_BOX *b) { return 0; }
float fn_1_2BE8(M656_SPHERE *a, M656_SPHERE *b) { return 0.0f; }
float fn_1_2C8C(M656_SPHERE *a, M656_SPHERE *b) { return 0.0f; }
