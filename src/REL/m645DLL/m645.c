/* @@HEAD@@ */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#include "REL/m645DLL/m645.h"
#include "string.h"

#include "datadir_enum.h"

#ifndef M_PI
#define M_PI 3.141592653589793
#endif

double cos(double x);
double sin(double x);
double tan(double x);
double atan2(double y, double x);
int rand8(void);

extern inline double fabs(double x)
{
    return __fabs(x);
}

extern inline float fabsf(float x)
{
    return (float)fabs((double)x);
}

static inline float atan2f(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}

static inline s16 M645TimeGet(void)
{
    return GwMgTime;
}

/* .bss comes out in reverse definition order */
M645_PLAYER *lbl_1_bss_160[4];
M645_TEAMMAN *lbl_1_bss_15C;
s32 lbl_1_bss_158; /* winning team, -1 before the end */
s32 lbl_1_bss_154; /* 1 once the result camera has settled */
s32 lbl_1_bss_150; /* partition layout, 0-3 */
s32 lbl_1_bss_14C; /* panel layout, 0-3 */
s32 lbl_1_bss_138[M645_LADDER_ROW]; /* partition of a row: 0 none, 1 left, 2 right */
M645_NODE lbl_1_bss_C[M645_PANEL_MAX];
M645_NODE *lbl_1_bss_8;

/* The computer players' target search, by difficulty */
s32 (*const lbl_1_rodata_60[4])(M645_PLAYER *player) = {
    fn_1_FC04,
    fn_1_F1BC,
    fn_1_FA1C,
    fn_1_FAF8,
};

/* The two ladders */
const M645_SEG lbl_1_rodata_70[2] = {
    { { -427.5f, 0.0f, 0.0f }, { 0.0f, 1400.0f, 0.0f } },
    { { 427.5f, 0.0f, 0.0f }, { 0.0f, 1400.0f, 0.0f } },
};

/* Floor heights, top to ground */
const float lbl_1_rodata_A0[M645_LADDER_ROW] = { 1200.0f, 900.0f, 600.0f, 300.0f, 0.0f };

/* Camera bits of the two teams */
const s32 lbl_1_rodata_B4[2] = { HU3D_CAM0, HU3D_CAM1 };

char *lbl_1_data_58[2] = { "no646madofuki-PC01splay", "no646madofuki-PC02mop" };

/* By tool */
unsigned int lbl_1_data_60[2] = {
    DATANUM(DATA_m645, 0x08),
    DATANUM(DATA_m645, 0x09),
};

/* By team and tool */
unsigned int lbl_1_data_68[2][2] = {
    { DATANUM(DATA_m645, 0x13), DATANUM(DATA_m645, 0x11) },
    { DATANUM(DATA_m645, 0x14), DATANUM(DATA_m645, 0x12) },
};

unsigned int lbl_1_data_78[M645_PLAYER_MOT_MAX] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mario, 0x68),
    DATANUM(DATA_mario, 0xAC),
    DATANUM(DATA_mario, 0xAA),
    DATANUM(DATA_mariomot, 0x06),
    DATANUM(DATA_mariomot, 0x07),
    DATANUM(DATA_mariomot, 0x18),
    DATANUM(DATA_mario, 0x11),
    DATANUM(DATA_mario, 0xAB),
    DATANUM(DATA_mario, 0xA9),
    DATANUM(DATA_mariomot, 0x00),
    0,
};

/* Day and night */
unsigned int lbl_1_data_B0[2][2] = {
    { DATANUM(DATA_m645, 0x00), DATANUM(DATA_m645, 0x01) },
    { DATANUM(DATA_m645, 0x02), DATANUM(DATA_m645, 0x03) },
};

/* By team */
unsigned int lbl_1_data_C0[2] = {
    DATANUM(DATA_m645, 0x0A),
    DATANUM(DATA_m645, 0x0B),
};

HuVecF lbl_1_data_C8[2] = {
    { -4.275f, 0.0f, 0.0f },
    { 4.275f, 0.0f, 0.0f },
};

unsigned int lbl_1_data_E0[4] = {
    DATANUM(DATA_m645, 0x0D),
    DATANUM(DATA_m645, 0x0E),
    DATANUM(DATA_m645, 0x0F),
    DATANUM(DATA_m645, 0x10),
};

/* Start positions */
HuVecF lbl_1_data_F0[4] = {
    { -150.0f, 0.0f, 0.0f },
    { 150.0f, 0.0f, 0.0f },
    { -150.0f, 0.0f, 0.0f },
    { 150.0f, 0.0f, 0.0f },
};

/* Not used */
HuVecF lbl_1_data_120[M645_PANEL_MAX] = {
    { -427.5f, 1400.0f, 80.0f },
    { -345.0f, 1400.0f, 80.0f },
    { -80.0f, 1400.0f, 80.0f },
    { 185.0f, 1400.0f, 80.0f },
    { 427.5f, 1400.0f, 80.0f },
    { -427.5f, 1100.0f, 80.0f },
    { -345.0f, 1100.0f, 80.0f },
    { -80.0f, 1100.0f, 80.0f },
    { 185.0f, 1100.0f, 80.0f },
    { 427.5f, 1100.0f, 80.0f },
    { -427.5f, 800.0f, 80.0f },
    { -345.0f, 800.0f, 80.0f },
    { -80.0f, 800.0f, 80.0f },
    { 185.0f, 800.0f, 80.0f },
    { 427.5f, 800.0f, 80.0f },
    { -427.5f, 500.0f, 80.0f },
    { -345.0f, 500.0f, 80.0f },
    { -80.0f, 500.0f, 80.0f },
    { 185.0f, 500.0f, 80.0f },
    { 427.5f, 500.0f, 80.0f },
    { -427.5f, 200.0f, 80.0f },
    { -345.0f, 200.0f, 80.0f },
    { -80.0f, 200.0f, 80.0f },
    { 185.0f, 200.0f, 80.0f },
    { 427.5f, 200.0f, 80.0f },
};

/* Panel centres */
HuVecF lbl_1_data_24C[M645_PANEL_MAX] = {
    { -427.5f, 1305.0f, -80.0f },
    { -265.0f, 1305.0f, -80.0f },
    { 0.0f, 1305.0f, -80.0f },
    { 265.0f, 1305.0f, -80.0f },
    { 427.5f, 1305.0f, -80.0f },
    { -427.5f, 1005.0f, -80.0f },
    { -265.0f, 1005.0f, -80.0f },
    { 0.0f, 1005.0f, -80.0f },
    { 265.0f, 1005.0f, -80.0f },
    { 427.5f, 1005.0f, -80.0f },
    { -427.5f, 705.0f, -80.0f },
    { -265.0f, 705.0f, -80.0f },
    { 0.0f, 705.0f, -80.0f },
    { 265.0f, 705.0f, -80.0f },
    { 427.5f, 705.0f, -80.0f },
    { -427.5f, 405.0f, -80.0f },
    { -265.0f, 405.0f, -80.0f },
    { 0.0f, 405.0f, -80.0f },
    { 265.0f, 405.0f, -80.0f },
    { 427.5f, 405.0f, -80.0f },
    { -427.5f, 105.0f, -80.0f },
    { -265.0f, 105.0f, -80.0f },
    { 0.0f, 105.0f, -80.0f },
    { 265.0f, 105.0f, -80.0f },
    { 427.5f, 105.0f, -80.0f },
};

/* Partitions */
M645_FLOOR lbl_1_data_378[M645_LADDER_ROW] = {
    { { -132.0f, 1200.0f, 0.0f }, { 132.0f, 1200.0f, 0.0f } },
    { { -132.0f, 900.0f, 0.0f }, { 132.0f, 900.0f, 0.0f } },
    { { -132.0f, 600.0f, 0.0f }, { 132.0f, 600.0f, 0.0f } },
    { { -132.0f, 300.0f, 0.0f }, { 132.0f, 300.0f, 0.0f } },
    { { -132.0f, 0.0f, 0.0f }, { 132.0f, 0.0f, 0.0f } },
};

/* Windows */
HuVecF lbl_1_data_3F0[12] = {
    { -265.0f, 1180.0f, -150.0f },
    { 0.0f, 1180.0f, -150.0f },
    { 265.0f, 1180.0f, -150.0f },
    { -265.0f, 880.0f, -150.0f },
    { 0.0f, 880.0f, -150.0f },
    { 265.0f, 880.0f, -150.0f },
    { -265.0f, 580.0f, -150.0f },
    { 0.0f, 580.0f, -150.0f },
    { 265.0f, 580.0f, -150.0f },
    { -265.0f, 280.0f, -150.0f },
    { 0.0f, 280.0f, -150.0f },
    { 265.0f, 280.0f, -150.0f },
};

/* Day and night */
unsigned int lbl_1_data_480[2] = {
    DATANUM(DATA_m645, 0x1D),
    DATANUM(DATA_m645, 0x20),
};

/* Day and night */
unsigned int lbl_1_data_488[2][2] = {
    { DATANUM(DATA_m645, 0x1E), DATANUM(DATA_m645, 0x1F) },
    { DATANUM(DATA_m645, 0x21), DATANUM(DATA_m645, 0x22) },
};

unsigned int lbl_1_data_498[12] = {
    DATANUM(DATA_m645, 0x1B),
    DATANUM(DATA_m645, 0x19),
    DATANUM(DATA_m645, 0x18),
    DATANUM(DATA_m645, 0x19),
    DATANUM(DATA_m645, 0x1B),
    DATANUM(DATA_m645, 0x1A),
    DATANUM(DATA_m645, 0x1A),
    DATANUM(DATA_m645, 0x18),
    DATANUM(DATA_m645, 0x1B),
    DATANUM(DATA_m645, 0x18),
    DATANUM(DATA_m645, 0x19),
    DATANUM(DATA_m645, 0x1A),
};

/* Camera positions and angles */
HuVecF lbl_1_data_4C8[2] = {
    { 265.0f, 280.0f, 1926.0f },
    { 0.0f, 674.0f, 2880.0f },
};

HuVecF lbl_1_data_4E0[2] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.01606052f, 0.0f, 0.0f },
};

/* Panel layouts: '@' is a dirty panel */
char *lbl_1_data_518[4][5] = {
    { "| @@|", "|@  |", "|@ @|", "| @ |", "-----" },
    { "|@  |", "| @@|", "| @ |", "|@ @|", "-----" },
    { "| @ |", "|@ @|", "| @@|", "|@  |", "-----" },
    { "|@ @|", "| @ |", "|@  |", "| @@|", "-----" },
};

/* Partition layouts: '!' is a partition */
char *lbl_1_data_574[4][M645_LADDER_ROW] = {
    { "  ", "! ", " !", " !", "--" },
    { " !", "  ", "! ", " !", "--" },
    { "! ", " !", "  ", "! ", "--" },
    { " !", "! ", " !", "  ", "--" },
};

/* @@PART1@@ */
M645_NODE *fn_1_2970(s32 no)
{
    return &lbl_1_bss_C[no];
}

s32 fn_1_2984(s32 no)
{
    return lbl_1_bss_138[no];
}

void fn_1_299C(s32 no, s32 value)
{
    lbl_1_bss_138[no] = value;
}

M645_PLAYER *fn_1_29B4(s32 no)
{
    return lbl_1_bss_160[no];
}

void fn_1_29CC(s32 *order)
{
    s32 grpPlayer[4] = { -1, -1, -1, -1 };
    s32 i;

    for (i = 0; i < 4; i++) {
        grpPlayer[GwPlayerConf[i].grpNo] = i;
    }
    if (grpPlayer[0] == -1 || grpPlayer[1] == -1 || grpPlayer[2] == -1 || grpPlayer[3] == -1) {
        for (i = 0; i < 4; i++) {
            order[i] = i;
        }
    } else {
        for (i = 0; i < 4; i++) {
            order[i] = GwPlayerConf[i].grpNo;
        }
    }
}

void fn_1_2ABC(OMOBJ *obj)
{
    M645_WORK *work = obj->data;
    s32 i;
    s32 order[4];
    s32 unused[2] = { 0, 2 };

    work->streamNo = -1;
    Hu3DLighInit();
    if (M645TimeGet() == 1) {
        HuVecF dir;
        HU3D_LIGHTID lightId;

        fn_1_2B8(&dir, 0.0f, -1000.0f, -3000.0f);
        fn_1_4F0(&dir, &dir);
        lightId = Hu3DGLightCreate(0.0f, 1000.0f, 3000.0f, dir.x, dir.y, dir.z, 64, 64, 255);
        Hu3DGLightStaticSet(lightId, TRUE);
        Hu3DGLightInfinitytSet(lightId);
        fn_1_2B8(&dir, 0.0f, -3000.0f, 1000.0f);
        fn_1_4F0(&dir, &dir);
        lightId = Hu3DGLightCreate(0.0f, 3000.0f, -1000.0f, dir.x, dir.y, dir.z, 255, 255, 255);
        Hu3DGLightStaticSet(lightId, TRUE);
        Hu3DGLightInfinitytSet(lightId);
    } else {
        HU3D_LIGHTID lightId = Hu3DGLightCreate(0.0f, 5000.0f, 1000.0f, 0.0f, 0.0f, -1.0f, 255, 255, 255);

        Hu3DGLightStaticSet(lightId, TRUE);
        Hu3DGLightInfinitytSet(lightId);
    }
    lbl_1_bss_158 = -1;
    lbl_1_bss_154 = 0;
    lbl_1_bss_14C = rand8() % 4;
    lbl_1_bss_150 = rand8() % 4;
    fn_1_29CC(order);
    fn_1_164(10, sizeof(M645_CAMERA), fn_1_32E8);
    fn_1_164(10, sizeof(M645_STAGE), fn_1_3F38);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_160[i] = fn_1_164(20, sizeof(M645_PLAYER), fn_1_8738);
        lbl_1_bss_160[i]->no = i;
        lbl_1_bss_160[i]->orderNo = order[i];
        lbl_1_bss_160[i]->side = order[i] < 2 ? 0 : 1;
    }
    fn_1_164(21, sizeof(M645_WALLMAN), fn_1_557C);
    lbl_1_bss_15C = fn_1_164(40, sizeof(M645_TEAMMAN), fn_1_405C);
    CharEffectLayerSet(5);
    fn_1_204(obj, fn_1_2F3C);
}

void fn_1_2F3C(OMOBJ *obj)
{
    M645_WORK *work = obj->data;

    if (MgSeqModeGet() == 2) {
        MgSeqModeChangeOff();
        work->timer = 0;
        fn_1_204(obj, fn_1_2F9C);
        return;
    }
}

void fn_1_2F9C(OMOBJ *obj)
{
    M645_WORK *work = obj->data;

    if (work->timer++ >= 620) {
        MgSeqModeNext();
        fn_1_204(obj, fn_1_2FFC);
        return;
    }
}

void fn_1_2FFC(OMOBJ *obj)
{
    M645_WORK *work = obj->data;

    if (work->streamNo == -1 && GameMesFXPlayCheck(MgSeqGameMesIdGet())) {
        work->streamNo = HuAudSStreamPlay(0x4C);
    }
    if (MgSeqModeGet() == 5) {
        fn_1_204(obj, fn_1_3084);
        return;
    }
}

void fn_1_3084(OMOBJ *obj)
{
    M645_WORK *work = obj->data;

    if (MgSeqModeGet() == 6) {
        fn_1_204(obj, fn_1_30D4);
        return;
    }
}

void fn_1_30D4(OMOBJ *obj)
{
    M645_WORK *work = obj->data;
    s32 winner[4] = { -1, -1, -1, -1 };
    s32 num = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_158 == lbl_1_bss_160[i]->side) {
            winner[num] = lbl_1_bss_160[i]->charNo;
            if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                GwPlayer[i].mgCoinBonus = 10;
            }
            num++;
        }
    }
    MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
    if (work->streamNo != -1) {
        HuAudSStreamFadeOut(work->streamNo, 100);
    }
    fn_1_204(obj, fn_1_3224);
}

void fn_1_3224(OMOBJ *obj)
{
    M645_WORK *work = obj->data;

    if (MgSeqModeGet() == 7) {
        MgSeqModeChangeOff();
        fn_1_204(obj, fn_1_3278);
        return;
    }
}

void fn_1_3278(OMOBJ *obj)
{
    M645_WORK *work = obj->data;

    if (lbl_1_bss_154 == 1 || lbl_1_bss_158 == -1) {
        MgSeqModeNext();
        MgSeqModeChangeOn();
        fn_1_204(obj, NULL);
        return;
    }
}

void fn_1_32E8(OMOBJ *obj)
{
    M645_CAMERA *work = obj->data;
    s32 i;
    float aspect;

    work->width = 320.0f;
    work->height = 480.0f;
    aspect = work->width / work->height;
    Hu3DCameraCreate(HU3D_CAM0 | HU3D_CAM1);
    Hu3DCameraPerspectiveSet(HU3D_CAM0 | HU3D_CAM1, 35.0f, 20.0f, 15000.0f, aspect);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 318.0f, work->height, 0.0f, 1.0f);
    Hu3DCameraViewportSet(HU3D_CAM1, 322.0f, 0.0f, work->width, work->height, 0.0f, 1.0f);
    Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 318, work->height);
    Hu3DCameraScissorSet(HU3D_CAM1, 322, 0, 318, work->height);
    {
        const HuVecF up = { 0.0f, 1.0f, 0.0f };
        const HuVecF down = { 0.0f, -1.0f, 0.0f };

        for (i = 0; i < 2; i++) {
            work->pos[i] = lbl_1_data_4C8[i];
            fn_1_2B8(&work->target[i], 0.0f, sin(lbl_1_data_4E0[i].x), -cos(lbl_1_data_4E0[i].z));
            fn_1_480(&work->target[i], &work->target[i], &work->pos[i]);
            work->up[i] = up;
        }
    }
    Hu3DCameraPosSetV(HU3D_CAM0, &work->pos[0], &work->up[0], &work->target[0]);
    Hu3DCameraPosSetV(HU3D_CAM1, &work->pos[0], &work->up[0], &work->target[0]);
    fn_1_204(obj, fn_1_35D8);
}

void fn_1_35D8(OMOBJ *obj)
{
    M645_CAMERA *work = obj->data;

    if (MgSeqModeGet() == 2) {
        work->timer = 0;
        fn_1_204(obj, fn_1_3634);
        return;
    }
}

void fn_1_3634(OMOBJ *obj)
{
    M645_CAMERA *work = obj->data;

    if (work->timer++ >= 521) {
        work->timer = 0;
        fn_1_204(obj, fn_1_3698);
        return;
    }
}

void fn_1_3698(OMOBJ *obj)
{
    M645_CAMERA *work = obj->data;
    s32 i;
    float t = work->timer / 60.0f;
    float aspect0;
    float aspect1;

    work->width = 640.0f - 320.0f * t;
    aspect0 = 320.0f / work->height;
    aspect1 = aspect0;
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 35.0f, 20.0f, 15000.0f, aspect0);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 320.0f, work->height, 0.0f, 1.0f);
    Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 318, work->height);
    if (aspect1 > 0.0f) {
        Hu3DCameraPerspectiveSet(HU3D_CAM1, 35.0f, 20.0f, 15000.0f, aspect1);
    }
    Hu3DCameraViewportSet(HU3D_CAM1, 320.0f, 0.0f, 320.0f, work->height, 0.0f, 1.0f);
    Hu3DCameraScissorSet(HU3D_CAM1, 322, 0, 320, work->height);
    for (i = 0; i < 2; i++) {
        HuVecF pos;
        HuVecF target;
        HuVecF up;
        HuVecF endPos = work->pos[1];
        HuVecF endTarget = work->target[1];

        if (i == 0) {
            endPos.x -= 32.0f;
            endTarget.x -= 32.0f;
        } else {
            endPos.x += 32.0f;
            endTarget.x += 32.0f;
        }
        pos.x = work->pos[0].x * (1.0f - t) + endPos.x * t;
        pos.y = work->pos[0].y * (1.0f - t) + endPos.y * t;
        pos.z = work->pos[0].z * (1.0f - t) + endPos.z * t;
        target.x = work->target[0].x * (1.0f - t) + endTarget.x * t;
        target.y = work->target[0].y * (1.0f - t) + endTarget.y * t;
        target.z = work->target[0].z * (1.0f - t) + endTarget.z * t;
        up.x = work->up[0].x * (1.0f - t) + work->up[1].x * t;
        up.y = work->up[0].y * (1.0f - t) + work->up[1].y * t;
        up.z = work->up[0].z * (1.0f - t) + work->up[1].z * t;
        Hu3DCameraPosSetV(lbl_1_rodata_B4[i], &pos, &up, &target);
    }
    if (work->timer++ >= 60) {
        work->timer = 0;
        fn_1_204(obj, fn_1_3B28);
        return;
    }
}

void fn_1_3B28(OMOBJ *obj)
{
    M645_CAMERA *work = obj->data;

    if (lbl_1_bss_158 != -1 && MgSeqModeGet() == 7) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        work->timer = 0;
        fn_1_204(obj, fn_1_3BA8);
        return;
    }
}

void fn_1_3BA8(OMOBJ *obj)
{
    M645_CAMERA *work = obj->data;
    s32 i;

    if (work->timer++ >= 60) {
        float height;
        float fov;
        float dist;
        float tanFov;

        Hu3DCameraPerspectiveSet(lbl_1_rodata_B4[lbl_1_bss_158], 35.0f, 20.0f, 15000.0f, 1.2f);
        Hu3DCameraViewportSet(lbl_1_rodata_B4[lbl_1_bss_158], 32.0f, 0.0f, 576.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(lbl_1_rodata_B4[lbl_1_bss_158], 0, 0, 640, 480);
        Hu3DCameraViewportSet(lbl_1_rodata_B4[(lbl_1_bss_158 + 1) % 2], 640.0f, 480.0f, 576.0f, 480.0f, 0.0f, 1.0f);
        height = 500.0f;
        fov = 0.61086524f;
        tanFov = tan(fov / 2.0f);
        dist = height / tanFov;
        Hu3DCameraPosSet(lbl_1_rodata_B4[lbl_1_bss_158], 0.0f, 300.0f, dist, 0.0f, 1.0f, 0.0f, 0.0f, 300.0f, 0.0f);
        WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
        work->timer = 0;
        for (i = 0; i < 4; i++) {
            fn_1_7694(lbl_1_bss_160[i]);
        }
        fn_1_204(obj, fn_1_3EC4);
        return;
    }
}

void fn_1_3EC4(OMOBJ *obj)
{
    M645_CAMERA *work = obj->data;

    if (work->timer++ >= 60) {
        lbl_1_bss_154++;
        fn_1_204(obj, NULL);
        return;
    }
}

void fn_1_3F38(OMOBJ *obj)
{
    M645_STAGE *work = obj->data;
    s32 i;

    work->mdlId = HuMemDirectMallocNum(HEAP_HEAP, sizeof(HU3D_MODELID) * 2, HU_MEMNUM_OVL);
    for (i = 0; i < 2; i++) {
        work->mdlId[i] = Hu3DModelCreateData(lbl_1_data_B0[M645TimeGet() == 0 ? 0 : 1][i]);
    }
    Hu3DModelLayerSet(work->mdlId[0], 4);
    Hu3DModelLayerSet(work->mdlId[1], 4);
    fn_1_204(obj, NULL);
}

M645_PANEL *fn_1_401C(s16 side, s16 no)
{
    M645_PANEL *panel = lbl_1_bss_15C->team[side]->panel[no];

    return panel;
}

void fn_1_405C(OMOBJ *obj)
{
    M645_TEAMMAN *work = obj->data;
    s32 i;

    for (i = 0; i < 2; i++) {
        work->team[i] = fn_1_164(40, sizeof(M645_TEAM), fn_1_43C0);
        work->team[i]->man = work;
        work->team[i]->no = i;
    }
    fn_1_204(obj, fn_1_40F4);
}

void fn_1_40F4(OMOBJ *obj)
{
    M645_TEAMMAN *work = obj->data;

    if (MgSeqModeGet() == 6) {
        fn_1_204(obj, fn_1_41F8);
        return;
    }
    if (work->team[0]->clearF || work->team[1]->clearF) {
        if (work->team[0]->clearF && work->team[1]->clearF) {
            lbl_1_bss_158 = rand8() % 2;
        } else {
            lbl_1_bss_158 = work->team[0]->clearF ? 0 : 1;
        }
        MgSeqModeSet(6);
        fn_1_204(obj, fn_1_41F8);
        return;
    }
}

void fn_1_41F8(OMOBJ *obj)
{
    M645_TEAMMAN *work = obj->data;
}

void fn_1_420C(M645_TEAM *team, HuVecF *pos)
{
    Hu3DModelPosSetV(team->cleanMdlId, pos);
    Hu3DModelAttrReset(team->cleanMdlId, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(team->cleanMdlId, 0.0f);
    Hu3DModelPosSetV(team->cleanMdlId2, pos);
    Hu3DModelAttrReset(team->cleanMdlId2, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(team->cleanMdlId2, 0.0f);
    HuAudFXPlay(team->no == 0 ? 0x7BB : 0x7BC);
}

void fn_1_42C8(M645_TEAM *team, s32 no)
{
    s32 col = no % 5 - 1;
    s32 row = no / 5;
    s32 windowNo = col + row * 3;

    if (M645TimeGet() == 1) {
        Hu3DModelAttrReset(team->lightMdlId[windowNo], HU3D_MOTATTR_PAUSE);
        HuAudFXPlay(team->no == 0 ? 0x7BD : 0x7BE);
    }
    if (team->windowMdlId[windowNo]) {
        Hu3DMotionSet(team->windowMdlId[windowNo], team->windowMotId[windowNo][0]);
    }
}

void fn_1_43C0(OMOBJ *obj)
{
    M645_TEAM *work = obj->data;
    s32 i;
    s32 col;
    s32 row;
    s32 k;
    s32 no;
    s32 num;
    char **map;
    s32 panelF[M645_PANEL_MAX];

    num = 0;
    no = 0;
    work->panelNum = 0;
    work->clearF = 0;
    map = lbl_1_data_518[lbl_1_bss_14C];
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 5; col++) {
            if ((s8)map[row][col] == '@') {
                panelF[no] = 1;
                num++;
            } else {
                panelF[no] = 0;
            }
            no++;
        }
    }
    for (i = 0; i < 12; i++) {
        col = i % 3 + 1;
        row = i / 3;
        if (panelF[col + row * 5]) {
            work->windowMdlId[i] = Hu3DModelCreateData(lbl_1_data_480[M645TimeGet()]);
            Hu3DModelLayerSet(work->windowMdlId[i], 2);
            Hu3DModelPosSetV(work->windowMdlId[i], &lbl_1_data_3F0[i]);
            Hu3DModelCameraSet(work->windowMdlId[i], lbl_1_rodata_B4[work->no]);
            for (k = 0; k < 2; k++) {
                work->windowMotId[i][k] = Hu3DJointMotionData(work->windowMdlId[i], lbl_1_data_488[M645TimeGet()][k]);
            }
            Hu3DMotionSet(work->windowMdlId[i], work->windowMotId[i][1]);
            Hu3DModelAttrSet(work->windowMdlId[i], HU3D_MOTATTR_LOOP);
        }
    }
    work->cleanMdlId = Hu3DModelCreateData(DATANUM(DATA_m645, 0x15));
    Hu3DModelLayerSet(work->cleanMdlId, 5);
    Hu3DModelCameraSet(work->cleanMdlId, lbl_1_rodata_B4[work->no]);
    Hu3DModelAttrSet(work->cleanMdlId, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_PAUSE);
    work->cleanMdlId2 = Hu3DModelCreateData(DATANUM(DATA_m645, 0x16));
    Hu3DModelLayerSet(work->cleanMdlId2, 5);
    Hu3DModelCameraSet(work->cleanMdlId2, lbl_1_rodata_B4[work->no]);
    work->cleanMotId = Hu3DJointMotionData(work->cleanMdlId2, DATANUM(DATA_m645, 0x17));
    Hu3DMotionSet(work->cleanMdlId2, work->cleanMotId);
    Hu3DModelAttrSet(work->cleanMdlId2, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_PAUSE);
    for (i = 0; i < M645_PANEL_MAX; i++) {
        work->panel[i] = fn_1_164(40, sizeof(M645_PANEL), fn_1_4A64);
        work->panel[i]->team = work;
        work->panel[i]->no = i;
        work->panel[i]->side = work->no;
        work->panel[i]->state = i >= 20 ? 7 : (panelF[i] ? 0 : 6);
    }
    for (i = 0; i < 2; i++) {
        work->mdlId[i] = Hu3DModelCreateData(lbl_1_data_C0[work->no]);
        Hu3DModelLayerSet(work->mdlId[i], 4);
        Hu3DModelCameraSet(work->mdlId[i], lbl_1_rodata_B4[work->no]);
        Hu3DModelPosSetV(work->mdlId[i], &lbl_1_data_C8[i]);
    }
    if (M645TimeGet() == 1) {
        for (i = 0; i < 12; i++) {
            HuVecF pos;

            col = i % 3 + 1;
            row = i / 3;
            pos = lbl_1_data_24C[col + row * 5];
            pos.z = -100.0f;
            work->lightMdlId[i] = Hu3DModelCreateData(lbl_1_data_498[i]);
            Hu3DModelLayerSet(work->lightMdlId[i], 4);
            Hu3DModelCameraSet(work->lightMdlId[i], lbl_1_rodata_B4[work->no]);
            Hu3DModelPosSetV(work->lightMdlId[i], &pos);
            Hu3DModelAttrSet(work->lightMdlId[i], HU3D_MOTATTR_PAUSE);
        }
    }
    fn_1_204(obj, fn_1_49CC);
}

void fn_1_49CC(OMOBJ *obj)
{
    M645_TEAM *work = obj->data;

    if (work->panelNum == 0) {
        work->clearF = 1;
        fn_1_204(obj, fn_1_4A28);
        return;
    }
}

void fn_1_4A28(OMOBJ *obj)
{
    M645_TEAM *work = obj->data;
}

void fn_1_4A3C(M645_PANEL *panel)
{
    panel->timer = 0;
    panel->state = 2;
}

void fn_1_4A50(M645_PANEL *panel)
{
    panel->timer = 0;
    panel->state = 5;
}

void fn_1_4A64(OMOBJ *obj)
{
    M645_PANEL *work = obj->data;
    s32 i;

    if (work->state != 7) {
        HuVecF pos;

        work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m645, 0x04));
        Hu3DModelLayerSet(work->mdlId, 5);
        Hu3DModelCameraSet(work->mdlId, lbl_1_rodata_B4[work->side]);
        pos = lbl_1_data_24C[work->no];
        Hu3DModelPosSetV(work->mdlId, &pos);
        Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
        work->effMdlId = Hu3DModelCreateData(DATANUM(DATA_m645, 0x0C));
        Hu3DModelLayerSet(work->effMdlId, 5);
        Hu3DModelCameraSet(work->effMdlId, lbl_1_rodata_B4[work->side]);
        pos.z += 10.0f;
        Hu3DModelPosSetV(work->effMdlId, &pos);
        Hu3DModelDispOff(work->effMdlId);
        for (i = 0; i < 4; i++) {
            work->motId[i] = Hu3DJointMotionData(work->effMdlId, lbl_1_data_E0[i]);
        }
        Hu3DMotionSet(work->effMdlId, work->motId[0]);
    }
    if (work->state == 7) {
        fn_1_204(obj, fn_1_5074);
    } else if (work->state == 0) {
        work->team->panelNum++;
        fn_1_204(obj, fn_1_4C80);
    } else {
        Hu3DModelDispOff(work->mdlId);
        fn_1_204(obj, fn_1_5074);
    }
}

void fn_1_4C80(OMOBJ *obj)
{
    M645_PANEL *work = obj->data;

    if (MgSeqModeGet() == 6) {
        fn_1_204(obj, NULL);
        return;
    }
    if (work->state == 2) {
        Hu3DModelDispOn(work->effMdlId);
        Hu3DMotionSet(work->effMdlId, work->motId[1]);
        work->timer = 0;
        fn_1_204(obj, fn_1_4D10);
        return;
    }
}

void fn_1_4D10(OMOBJ *obj)
{
    M645_PANEL *work = obj->data;

    if (MgSeqModeGet() == 6) {
        fn_1_204(obj, NULL);
        return;
    }
    if (work->timer++ >= 80) {
        work->state = 3;
        fn_1_204(obj, fn_1_4D90);
        return;
    }
}

void fn_1_4D90(OMOBJ *obj)
{
    M645_PANEL *work = obj->data;

    if (MgSeqModeGet() == 6) {
        fn_1_204(obj, NULL);
        return;
    }
    if (work->motId[1] == Hu3DMotionIDGet(work->effMdlId) && Hu3DMotionEndCheck(work->effMdlId)) {
        Hu3DMotionSet(work->effMdlId, work->motId[2]);
    }
    if (work->state == 5) {
        Hu3DMotionSet(work->effMdlId, work->motId[3]);
        work->timer = 0;
        fn_1_204(obj, fn_1_4E48);
        return;
    }
}

void fn_1_4E48(OMOBJ *obj)
{
    M645_PANEL *work = obj->data;

    if (MgSeqModeGet() == 6) {
        fn_1_204(obj, NULL);
        return;
    }
    work->timer++;
    if (work->timer == 10) {
        Hu3DModelAttrReset(work->mdlId, HU3D_MOTATTR_PAUSE);
    }
    if (work->timer >= 80) {
        work->state = 6;
        Hu3DModelDispOff(work->mdlId);
        work->team->panelNum--;
        Hu3DModelDispOff(work->effMdlId);
        fn_1_420C(work->team, &lbl_1_data_24C[work->no]);
        fn_1_42C8(work->team, work->no);
        fn_1_204(obj, fn_1_5074);
        return;
    }
}

void fn_1_5074(OMOBJ *obj)
{
    M645_PANEL *work = obj->data;
}

/* Pushes the players of a team apart */
void fn_1_5088(float radius)
{
    s32 i;
    s32 j;
    HuVecF push[4];

    memset(push, 0, sizeof(push));
    for (i = 0; i < 4; i++) {
        M645_PLAYER *player = fn_1_29B4(i);
        M645_CAPSULE capsule;
        M645_BOX box;
        HuVecF pos = player->pos;

        pos.y += radius;
        player->hitF = 0;
        capsule.seg.origin = pos;
        capsule.seg.dir.x = 0.0f;
        capsule.seg.dir.y = player->height - 2.0f * radius;
        capsule.seg.dir.z = 0.0f;
        capsule.radius = radius;
        fn_1_708(&box, &capsule);
        for (j = 0; j < 4; j++) {
            M645_PLAYER *other = fn_1_29B4(j);

            if (i != j && player->side == other->side) {
                M645_CAPSULE otherCapsule;
                M645_BOX otherBox;
                HuVecF diff;
                HuVecF dir;
                HuVecF otherPos = other->pos;

                otherPos.y += radius;
                fn_1_4B8(&diff, &pos, &otherPos);
                fn_1_4F0(&dir, &diff);
                otherCapsule.seg.origin = otherPos;
                otherCapsule.seg.dir.x = 0.0f;
                otherCapsule.seg.dir.y = other->height - 2.0f * radius;
                otherCapsule.seg.dir.z = 0.0f;
                otherCapsule.radius = radius;
                fn_1_708(&otherBox, &otherCapsule);
                if (fn_1_BC8(&box, &otherBox)) {
                    float dist = fn_1_1D70(&capsule.seg, &otherCapsule.seg, NULL, NULL);

                    if (dist <= radius + radius) {
                        float len;

                        if (player->state != other->state) {
                            len = radius + radius - dist;
                        } else {
                            len = 0.5f * (radius + radius - dist);
                        }
                        if (player->state == 0) {
                            push[i].x += dir.x * len;
                        } else if (player->state == 1) {
                            push[i].y += dir.y * len;
                        }
                        player->hitF = 1;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        M645_PLAYER *player = fn_1_29B4(i);

        fn_1_480(&player->pos, &player->pos, &push[i]);
    }
}

/* Pushes the players out of the partitions */
void fn_1_53B4(M645_WALLMAN *work, float radius)
{
    s32 i;
    s32 j;
    HuVecF push[4];

    memset(push, 0, sizeof(push));
    for (i = 0; i < 4; i++) {
        M645_PLAYER *player = fn_1_29B4(i);
        M645_BOX box;
        M645_SPHERE sphere;

        sphere.pos = player->pos;
        sphere.pos.y += radius;
        sphere.radius = radius;
        fn_1_B34(&box, &sphere);
        for (j = 0; j < work->num; j++) {
            M645_WALL *wall = &work->wall[j];

            if (fn_1_BC8(&wall->box, &box)) {
                float dist = fn_1_F6C(&sphere, &wall->rect, NULL, NULL);

                if (0.0f == dist) {
                    dist = fn_1_E40(&sphere.pos, &wall->rect, NULL, NULL);
                    if (sphere.pos.x > wall->rect.origin.x) {
                        push[i].x += radius - dist;
                    } else {
                        push[i].x -= radius - dist;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        M645_PLAYER *player = fn_1_29B4(i);

        fn_1_480(&player->pos, &player->pos, &push[i]);
    }
}

void fn_1_557C(OMOBJ *obj)
{
    M645_WALLMAN *work = obj->data;
    s32 i;
    s32 j;
    s32 k;
    s32 no;
    HU3D_MODELID mdlId0 = -1;
    HU3D_MODELID mdlId1 = -1;
    char **map = lbl_1_data_574[lbl_1_bss_150];

    work->num = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if ((s8)map[i][j] == '!') {
                work->num++;
            }
        }
    }
    work->wall = HuMemDirectMallocNum(HEAP_HEAP, work->num * sizeof(M645_WALL), HU_MEMNUM_OVL);
    memset(work->wall, 0, work->num * sizeof(M645_WALL));
    no = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if ((s8)map[i][j] == '!') {
                HuVecF edge0 = { 0.0f, 200.0f, 0.0f };
                HuVecF edge1 = { 0.0f, 0.0f, 200.0f };
                HuVecF pos = (&lbl_1_data_378[i].left)[j];
                HU3D_MODELID mdlId[2];
                M645_RECT *rect = &work->wall[no].rect;
                float rotY = 360.0f * frandf();

                rect->origin.x = pos.x;
                rect->origin.y = pos.y;
                rect->origin.z = pos.z - 100.0f;
                rect->edge0 = edge0;
                rect->edge1 = edge1;
                fn_1_8C0(&work->wall[no].box, rect);
                if (mdlId0 == -1) {
                    mdlId[0] = mdlId0 = Hu3DModelCreateData(DATANUM(DATA_m645, 0x05));
                } else {
                    mdlId[0] = Hu3DModelLink(mdlId0);
                }
                if (mdlId1 == -1) {
                    mdlId[1] = mdlId1 = Hu3DModelCreateData(DATANUM(DATA_m645, 0x06));
                } else {
                    mdlId[1] = Hu3DModelLink(mdlId1);
                }
                for (k = 0; k < 2; k++) {
                    Hu3DModelLayerSet(mdlId[k], 5);
                    Hu3DModelCameraSet(mdlId[k], lbl_1_rodata_B4[k]);
                    Hu3DModelPosSetV(mdlId[k], &pos);
                    Hu3DModelRotSet(mdlId[k], 0.0f, rotY, 0.0f);
                }
                no++;
            }
        }
    }
    memset(lbl_1_bss_138, 0, sizeof(lbl_1_bss_138));
    for (i = 0; i < M645_LADDER_ROW; i++) {
        for (j = 0; j < 2; j++) {
            if ((s8)lbl_1_data_574[lbl_1_bss_150][i][j] == '!') {
                fn_1_299C(i, j + 1);
                break;
            }
        }
    }
    {
        s32 nodeNo;
        s32 linkNum;

        for (nodeNo = 0; nodeNo < M645_PANEL_MAX; nodeNo++) {
            linkNum = 0;
            if (nodeNo % 5 == 0) {
                linkNum++;
                if (nodeNo >= 5) {
                    linkNum++;
                }
                if (nodeNo <= 15) {
                    linkNum++;
                }
            } else if (nodeNo % 5 == 4) {
                linkNum++;
                if (nodeNo >= 9) {
                    linkNum++;
                }
                if (nodeNo <= 19) {
                    linkNum++;
                }
            } else if (nodeNo % 5 == 1) {
                linkNum++;
                if (fn_1_2984(nodeNo / 5) != 1) {
                    linkNum++;
                }
            } else if (nodeNo % 5 == 3) {
                linkNum++;
                if (fn_1_2984(nodeNo / 5) != 2) {
                    linkNum++;
                }
            } else if (nodeNo % 5 == 2) {
                if (fn_1_2984(nodeNo / 5) == 0) {
                    linkNum += 2;
                } else if (fn_1_2984(nodeNo / 5) == 1) {
                    linkNum++;
                } else if (fn_1_2984(nodeNo / 5) == 2) {
                    linkNum++;
                }
            }
            fn_1_2970(nodeNo)->num = linkNum;
            fn_1_2970(nodeNo)->link = HuMemDirectMallocNum(HEAP_HEAP, linkNum * sizeof(M645_NODE *), HU_MEMNUM_OVL);
        }
        for (nodeNo = 0; nodeNo < M645_PANEL_MAX; nodeNo++) {
            s32 linkNo = 0;

            if (nodeNo % 5 == 0) {
                fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo + 1);
                if (nodeNo >= 5) {
                    fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo - 5);
                }
                if (nodeNo <= 15) {
                    fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo + 5);
                }
            } else if (nodeNo % 5 == 4) {
                fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo - 1);
                if (nodeNo >= 9) {
                    fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo - 5);
                }
                if (nodeNo <= 19) {
                    fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo + 5);
                }
            } else if (nodeNo % 5 == 1) {
                fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo - 1);
                if (fn_1_2984(nodeNo / 5) != 1) {
                    fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo + 1);
                }
            } else if (nodeNo % 5 == 3) {
                fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo + 1);
                if (fn_1_2984(nodeNo / 5) != 2) {
                    fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo - 1);
                }
            } else if (nodeNo % 5 == 2) {
                if (fn_1_2984(nodeNo / 5) == 0) {
                    fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo - 1);
                    fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo + 1);
                } else if (fn_1_2984(nodeNo / 5) == 1) {
                    fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo + 1);
                } else if (fn_1_2984(nodeNo / 5) == 2) {
                    fn_1_2970(nodeNo)->link[linkNo++] = fn_1_2970(nodeNo - 1);
                }
            }
            fn_1_2970(nodeNo)->no = nodeNo;
        }
    }
    fn_1_204(obj, fn_1_6284);
}

void fn_1_6284(OMOBJ *obj)
{
    M645_WALLMAN *work = obj->data;

    fn_1_5088(55.0f);
    fn_1_53B4(work, 100.0f);
    if (MgSeqModeGet() == 6) {
        fn_1_204(obj, NULL);
        return;
    }
}

void fn_1_62F8(OMOBJ *obj)
{
    M645_WALLMAN *work = obj->data;
}

void fn_1_630C(M645_MIRROR *work, s16 motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        if (motNo == 6 || motNo == 7 || motNo == 4 || motNo == 5) {
            attr = HU3D_MOTATTR_NONE;
        }
        if (work->ovlF) {
            Hu3DMotionOverlayReset(work->mdlId);
            work->ovlF = 0;
        }
        Hu3DMotionShiftSet(work->mdlId, work->player->obj->mtnId[work->motNo], 0.0f, shift, attr);
        if (motNo == 0 || motNo == 1 || motNo == 2 || motNo == 9) {
            Hu3DMotionOverlaySet(work->mdlId, work->player->obj->mtnId[work->player->toolNo == 0 ? 10 : 11]);
            Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_OVL_LOOP);
            work->ovlF = 1;
        }
    }
    if (work->motNo == 3) {
        Hu3DMotionTimeSet(work->mdlId, Hu3DMotionTimeGet(work->player->obj->mdlId[0]));
    }
}

void fn_1_649C(OMOBJ *obj)
{
    M645_MIRROR *work = obj->data;
    s16 charNo = work->player->charNo;
    s16 side = work->player->side;
    HSF_OBJECT *object;
    HSF_DATA *hsf;

    work->mdlId = Hu3DModelLink(work->player->obj->mdlId[0]);
    hsf = Hu3DData[work->mdlId].hsf;
    object = hsf->object;
    object->flags &= ~2;
    Hu3DModelCameraSet(work->mdlId, lbl_1_rodata_B4[side]);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_CULL_FRONT);
    Hu3DModelAmbSet(work->mdlId, 0.2f, 0.2f, 0.2f);
    Hu3DModelLayerSet(work->mdlId, 3);
    Hu3DModelScaleSet(work->mdlId, -1.0f, 1.0f, 1.0f);
    Hu3DModelDispOff(work->mdlId);
    Hu3DModelPosSetV(work->mdlId, &work->player->pos);
    fn_1_204(obj, fn_1_65E8);
}

void fn_1_65E8(OMOBJ *obj)
{
    M645_MIRROR *work = obj->data;
    HU3D_MODELID mdlId = work->player->obj->mdlId[0];
    HuVecF rot;
    HuVecF scale;
    HuVecF pos;

    pos = work->player->pos;
    pos.z = -300.0f;
    Hu3DModelPosSetV(work->mdlId, &pos);
    fn_1_630C(work, work->player->motNo, 5.0f, HU3D_MOTATTR_LOOP);
    fn_1_2B8(&rot, 0.0f, 180.0f * work->player->rotY / M_PI, 0.0f);
    Hu3DModelRotSet(work->mdlId, rot.x, 180.0f + -rot.y, rot.z);
    Hu3DModelScaleGet(mdlId, &scale);
    Hu3DModelScaleSet(work->mdlId, -scale.x, scale.y, scale.z);
    if (MgSeqModeGet() == 5) {
        Hu3DModelDispOn(work->mdlId);
        fn_1_204(obj, fn_1_6884);
        return;
    }
}

void fn_1_6884(OMOBJ *obj)
{
    M645_MIRROR *work = obj->data;
    HU3D_MODELID mdlId = work->player->obj->mdlId[0];
    HuVecF rot;
    HuVecF scale;
    HuVecF pos;

    pos = work->player->pos;
    pos.z = -300.0f;
    Hu3DModelPosSetV(work->mdlId, &pos);
    fn_1_630C(work, work->player->motNo, 5.0f, HU3D_MOTATTR_LOOP);
    fn_1_2B8(&rot, 0.0f, 180.0f * work->player->rotY / M_PI, 0.0f);
    Hu3DModelRotSet(work->mdlId, rot.x, 180.0f + -rot.y, rot.z);
    Hu3DModelScaleGet(mdlId, &scale);
    Hu3DModelScaleSet(work->mdlId, -scale.x, scale.y, scale.z);
    if (MgSeqModeGet() == 6) {
        fn_1_204(obj, fn_1_6B14);
        return;
    }
}

void fn_1_6B14(OMOBJ *obj)
{
    M645_MIRROR *work = obj->data;
    HuVecF pos = work->player->pos;

    pos.z = -300.0f;
    Hu3DModelPosSetV(work->mdlId, &pos);
    if (MgSeqModeGet() == 8) {
        fn_1_204(obj, fn_1_65E8);
        return;
    }
}

/* The mark over a player's head */
void fn_1_6BA0(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particleP->data;
    float scale;

    if (data->time >= 0) {
        if (data->time < 8) {
            scale = 0.3f + sin(M_PI * (40.0f + 10.0f * (data->time + 1)) / 180.0);
            data->scale = 50.0f * scale;
            data->color.a = 255;
            scale = sin(M_PI * (0.3f + 15.0f * (data->time + 1)) / 180.0);
        } else {
            scale = sin(M_PI * (0.3f + 15.0f * 9) / 180.0);
        }
        data->pos.x = data->accel.x;
        data->pos.y = data->accel.y + 150.0f * scale;
        data->pos.z = data->accel.z;
        data->time++;
        if (data->time > 20) {
            data->color.a -= 32;
            data->scale -= 8.0f;
            if (data->scale < 0.0f) {
                data->scale = 0.0f;
                data->time = -1;
            }
        }
    }
}

void fn_1_6DC0(M645_PLAYER *player)
{
    float height;
    HU3D_PARTICLE *particleP;
    HU3D_PARTICLE_DATA *data;
    HuVecF pos;

    height = (player->charNo == 2 || player->charNo == 5) ? 120.0f : (player->charNo == 6 ? 150.0f : 100.0f);
    Hu3DModelObjPosGet(player->toolObj->mdlId[0], lbl_1_data_58[player->toolNo], &pos);
    particleP = Hu3DData[player->markMdlId].hookData;
    data = particleP->data;
    data->time = 0;
    data->scale = 1.0f;
    data->accel.x = pos.x;
    data->accel.y = pos.y + height;
    data->accel.z = pos.z;
    data->time = 0;
}

/* The spray */
void fn_1_6F20(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particleP->data;
    s32 i;

    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time++;
            data->vel.x = 2.0f * frandf() - 1.0f;
            data->vel.y = 2.0f * frandf() - 1.0f;
            data->vel.z = 0.0f;
            data->color.r = data->color.g = data->color.b = 224;
            data->color.a = 128;
            data->scale = 56.0f;
        }
        if (data->time == 1) {
            s32 alpha;

            fn_1_480(&data->pos, &data->pos, &data->vel);
            data->scale *= 1.075f;
            alpha = data->color.a - 8;
            if (alpha < 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = alpha;
        }
    }
}

s32 fn_1_7088(s32 no)
{
    M645_PLAYER *player = fn_1_29B4(no);
    s32 row = player->row;
    s32 col;

    if (player->state == 1) {
        col = player->ladderNo == 0 ? 0 : 4;
    } else {
        col = lbl_1_data_378[row].left.x > player->pos.x ? 1 : (lbl_1_data_378[row].right.x < player->pos.x ? 3 : 2);
    }
    return col + row * 5;
}

void fn_1_7160(M645_PLAYER *player, s16 motNo, float shift, u32 attr, s32 seF)
{
    if (player->motNo != motNo) {
        player->motNo = motNo;
        if (player->ovlF) {
            Hu3DMotionOverlayReset(player->obj->mdlId[0]);
            player->ovlF = 0;
        }
        CharMotionShiftSet(player->charNo, player->obj->mtnId[player->motNo], 0.0f, shift, attr);
        if (motNo == 0 || motNo == 1 || motNo == 2 || motNo == 9) {
            Hu3DMotionOverlaySet(player->obj->mdlId[0], player->obj->mtnId[player->toolNo == 0 ? 10 : 11]);
            Hu3DModelAttrSet(player->obj->mdlId[0], HU3D_MOTATTR_OVL_LOOP);
            player->ovlF = 1;
        }
        if (seF) {
            if (motNo == 4) {
                HuAudFXPlay(player->side == 0 ? 0x7B7 : 0x7B8);
            } else if (motNo == 5) {
                HuAudFXPlay(player->side == 0 ? 0x7B9 : 0x7BA);
            }
        }
    }
}

/* Turns an angle towards another by a fraction of the difference */
float fn_1_72FC(float from, float to, float div)
{
    HuVecF toDir;
    HuVecF fromDir;
    float diff;
    float cross;
    float angle;

    fn_1_2B8(&toDir, sin(to), 0.0f, cos(to));
    fn_1_2B8(&fromDir, sin(from), 0.0f, cos(from));
    diff = fn_1_20C(fn_1_418(&toDir, &fromDir));
    cross = toDir.x * fromDir.z - toDir.z * fromDir.x;
    angle = from;
    if (cross >= 0.0f) {
        angle += diff / div;
    } else if (cross < 0.0f) {
        angle -= diff / div;
    }
    while (angle > 2.0 * M_PI) {
        angle -= 2.0 * M_PI;
    }
    while (angle < -2.0 * M_PI) {
        angle += 2.0 * M_PI;
    }
    return angle;
}

void fn_1_74C4(M645_PLAYER *player)
{
    player->pos = lbl_1_data_F0[player->orderNo];
    Hu3DModelPosSetV(player->obj->mdlId[0], &player->pos);
    player->rotY = 0.0f;
    Hu3DModelRotSet(player->obj->mdlId[0], 0.0f, 180.0f * player->rotY / M_PI, 0.0f);
    player->motNo = -1;
    fn_1_7160(player, 0, 0.0f, HU3D_MOTATTR_LOOP, 0);
    Hu3DMotionSpeedSet(player->obj->mdlId[0], 1.0f);
}

void fn_1_7694(M645_PLAYER *player)
{
    player->pos = lbl_1_data_F0[player->orderNo];
    Hu3DModelPosSetV(player->obj->mdlId[0], &player->pos);
    player->rotY = 0.0f;
    Hu3DModelRotSet(player->obj->mdlId[0], 0.0f, 180.0f * player->rotY / M_PI, 0.0f);
    player->motNo = -1;
    fn_1_7160(player, 12, 0.0f, HU3D_MOTATTR_LOOP, 0);
    Hu3DMotionSpeedSet(player->obj->mdlId[0], 1.0f);
}

/* The shadow shrinks as the player climbs */
void fn_1_780C(M645_PLAYER *player)
{
    HuVecF pos = player->pos;

    if (player->state == 1) {
        float scale = 1.0f - player->pos.y / 1500.0f;

        pos.y = 0.0f;
        Hu3DModelScaleSet(player->shadowMdlId, scale, 1.0f, scale);
    } else {
        Hu3DModelScaleSet(player->shadowMdlId, 1.0f, 1.0f, 1.0f);
    }
    Hu3DModelPosSetV(player->shadowMdlId, &pos);
}

s32 fn_1_78F4(M645_PLAYER *player, HuVecF *stick, s32 panelF)
{
    s32 i;
    float len = fn_1_2C8(stick);
    float speed = 8.0f * stick->x;
    s16 motNo = len >= 0.8f ? 2 : (len > 0.0f ? 1 : 0);

    fn_1_7160(player, motNo, 8.0f, HU3D_MOTATTR_LOOP, 1);
    if (len > 0.0f) {
        player->rotY = fn_1_72FC(player->rotY, atan2f(stick->x, stick->z), 10.0f);
    }
    player->pos.x += speed;
    Hu3DModelPosSetV(player->obj->mdlId[0], &player->pos);
    Hu3DModelRotSet(player->obj->mdlId[0], 0.0f, 180.0f * player->rotY / M_PI, 0.0f);
    fn_1_780C(player);
    if (panelF) {
        for (i = 0; i < M645_PANEL_MAX; i++) {
            M645_SPHERE sphere;
            M645_SPHERE panelSphere;

            sphere.pos = player->pos;
            sphere.pos.y += 40.0f;
            sphere.radius = 40.0f;
            panelSphere.pos = lbl_1_data_24C[i];
            panelSphere.pos.z = 0.0f;
            panelSphere.radius = 70.0f;
            if (fn_1_2518(&panelSphere, &sphere) <= 0.0f) {
                M645_PANEL *panel = fn_1_401C(player->side, i);

                if (player->toolNo == 0 && fn_1_401C(player->side, i)->state == 0) {
                    fn_1_401C(player->side, i)->state = 1;
                    player->panelNo = i;
                    player->state = 2;
                    return 1;
                }
                if (player->toolNo == 1 && fn_1_401C(player->side, i)->state == 3) {
                    fn_1_401C(player->side, i)->state = 4;
                    player->panelNo = i;
                    player->state = 3;
                    return 1;
                }
            }
        }
    }
    return 0;
}

void fn_1_80CC(M645_PLAYER *player, HuVecF *stick)
{
    s32 i;
    s32 stopF;
    HU3D_MODELID mdlId;
    float stickX;
    float speed;
    HuVecF vel = { 0.0f, 0.0f, 0.0f };

    mdlId = player->obj->mdlId[0];
    stopF = 0;
    speed = 8.0f * stick->y;
    stickX = stick->x;
    player->rotY = 3.1415927f;
    vel.y += speed;
    vel.x += (lbl_1_rodata_70[player->ladderNo].origin.x - player->pos.x) / 5.0f;
    if (player->pos.y < 0.0f) {
        player->pos.y = 0.0f;
        stopF = 1;
    }
    if (player->pos.y > 1250.0f) {
        player->pos.y = 1250.0f;
        stopF = 1;
    }
    for (i = 0; i < M645_LADDER_ROW; i++) {
        if (player->pos.y >= lbl_1_rodata_A0[i] - 100.0f && player->pos.y < 100.0f + lbl_1_rodata_A0[i]) {
            if ((player->ladderNo == 0 && stickX >= 0.5f) || (player->ladderNo == 1 && stickX <= -0.5f)) {
                float dist = lbl_1_rodata_A0[i] - player->pos.y;

                dist = dist > 8.0f ? 8.0f : (dist < -8.0f ? -8.0f : dist);
                vel.y = dist;
                if (fabsf(lbl_1_rodata_A0[i] - player->pos.y) < 0.02f) {
                    vel.x = 8.0f * stickX;
                    vel.y = 0.0f;
                }
            }
        }
    }
    for (i = 0; i < M645_LADDER_ROW; i++) {
        if (player->pos.y >= lbl_1_rodata_A0[i]) {
            player->row = i;
            break;
        }
    }
    if (vel.y > 8.0f) {
        vel.y = 8.0f;
    }
    if (vel.y < -8.0f) {
        vel.y = -8.0f;
    }
    fn_1_480(&player->pos, &player->pos, &vel);
    if (player->pos.y < 0.0f) {
        player->pos.y = 0.0f;
        stopF = 1;
    }
    if (player->pos.y > 1250.0f) {
        player->pos.y = 1250.0f;
        stopF = 1;
    }
    fn_1_7160(player, 3, 8.0f, HU3D_MOTATTR_LOOP, 0);
    if (stopF) {
        Hu3DMotionSpeedSet(mdlId, 0.0f);
    } else {
        Hu3DMotionSpeedSet(mdlId, 2.0f * (fabsf(vel.y) / 8.0f));
    }
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSet(mdlId, 0.0f, 180.0f * player->rotY / M_PI, 0.0f);
    fn_1_780C(player);
}

void fn_1_8738(OMOBJ *obj)
{
    M645_PLAYER *player = obj->data;
    s32 i;
    HU3D_MODELID mdlId;
    HU3D_PARTICLE_DATA *markData;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *markP;
    HU3D_PARTICLE *particleP;
    s32 toolNo[4] = { 0, 1, 0, 1 };

    player->charNo = GwPlayerConf[player->no].charNo;
    player->motNo = -1;
    player->state = 0;
    player->toolNo = toolNo[player->orderNo];
    player->row = 4;
    for (i = 0; i < 4; i++) {
        if (i != player->no && player->side == fn_1_29B4(i)->side) {
            player->partnerNo = i;
        }
    }
    player->unk50 = 0;
    player->height = CharModelHeightGet(player->charNo);
    player->comWait = 0;
    player->comTimer = rand8() % 180;
    player->comMode = rand8() % 2;
    player->obj = omAddObjEx(lbl_1_bss_0, 101, 3, 14, 0, NULL);
    omSetStatBit(player->obj, OM_STAT_MODELPAUSE);
    mdlId = player->obj->mdlId[0] = CharModelCreate(player->charNo, CHAR_MODEL2);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_B4[player->side]);
    Hu3DModelLayerSet(mdlId, 7);
    player->itemMdlId = Hu3DModelCreateData(lbl_1_data_68[player->side][player->toolNo]);
    Hu3DModelCameraSet(player->itemMdlId, lbl_1_rodata_B4[player->side]);
    Hu3DModelLayerSet(player->itemMdlId, 7);
    player->obj->mdlId[2] = Hu3DParticleCreate(HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 2), HU_MEMNUM_OVL)), 60);
    Hu3DModelCameraSet(player->obj->mdlId[2], lbl_1_rodata_B4[player->side]);
    Hu3DModelLayerSet(player->obj->mdlId[2], 6);
    Hu3DModelHookSet(mdlId, CharModelItemHookGet(player->charNo, CHAR_MODEL2, 0), player->itemMdlId);
    for (i = 0; i < M645_PLAYER_MOT_MAX; i++) {
        player->obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_78[i]);
    }
    CharMotionDataClose(player->charNo);
    fn_1_7160(player, 0, 0.0f, HU3D_MOTATTR_LOOP, 0);
    player->toolObj = omAddObjEx(lbl_1_bss_0, 40, 1, 1, OM_GRP_NONE, NULL);
    player->toolObj->mdlId[0] = Hu3DModelCreateData(lbl_1_data_60[player->toolNo]);
    player->toolObj->mtnId[0] = Hu3DJointMotionData(player->toolObj->mdlId[0], lbl_1_data_60[player->toolNo]);
    Hu3DModelCameraSet(player->toolObj->mdlId[0], lbl_1_rodata_B4[player->side]);
    Hu3DModelLayerSet(player->toolObj->mdlId[0], 6);
    player->shadowMdlId = Hu3DModelCreateData(DATANUM(DATA_m645, 0x1C));
    Hu3DModelCameraSet(player->shadowMdlId, lbl_1_rodata_B4[player->side]);
    Hu3DModelLayerSet(player->shadowMdlId, 7);
    {
        void *animData = HuDataSelHeapReadNum(DATANUM(DATA_effect, 7), HU_MEMNUM_OVL, HEAP_MODEL);
        ANIMDATA *anim = HuSprAnimRead(animData);

        player->markMdlId = Hu3DParticleCreate(anim, 1);
    }
    Hu3DParticleHookSet(player->markMdlId, fn_1_6BA0);
    Hu3DModelCameraSet(player->markMdlId, lbl_1_rodata_B4[player->side]);
    Hu3DModelLayerSet(player->markMdlId, 5);
    Hu3DModelAttrSet(player->markMdlId, HU3D_ATTR_ZCMP_OFF);
    Hu3DParticleBlendModeSet(player->markMdlId, 0);
    {
        s32 j;

        markP = Hu3DData[player->markMdlId].hookData;
        markData = markP->data;
        for (j = 0; j < markP->maxCnt; j++, markData++) {
            markData->scale = 0.0f;
            markData->time = -1;
        }
    }
    particleP = Hu3DData[player->obj->mdlId[2]].hookData;
    Hu3DParticleBlendModeSet(player->obj->mdlId[2], 1);
    Hu3DParticleHookSet(player->obj->mdlId[2], fn_1_6F20);
    Hu3DModelPosSet(player->obj->mdlId[2], 0.0f, 0.0f, 0.0f);
    {
        s32 j;

        data = particleP->data;
        for (j = 0; j < particleP->maxCnt; j++, data++) {
            data->time = -1;
            data->scale = 0.0f;
        }
    }
    if (player->toolNo == 0) {
        player->demoMdlId = Hu3DModelCreateData(DATANUM(DATA_m645, 0x04));
        Hu3DModelLayerSet(player->demoMdlId, 5);
        Hu3DModelCameraSet(player->demoMdlId, lbl_1_rodata_B4[player->side]);
        Hu3DModelPosSet(player->demoMdlId, 265.0f, 152.0f, -75.0f);
        Hu3DModelAttrSet(player->demoMdlId, HU3D_MOTATTR_PAUSE);
        player->demoEffMdlId = Hu3DModelCreateData(DATANUM(DATA_m645, 0x0C));
        Hu3DModelLayerSet(player->demoEffMdlId, 5);
        Hu3DModelCameraSet(player->demoEffMdlId, lbl_1_rodata_B4[player->side]);
        Hu3DModelPosSet(player->demoEffMdlId, 265.0f, 152.0f, -65.0f);
        Hu3DModelDispOff(player->demoEffMdlId);
        for (i = 0; i < 4; i++) {
            player->demoMotId[i] = Hu3DJointMotionData(player->demoEffMdlId, lbl_1_data_E0[i]);
        }
        Hu3DMotionSet(player->demoEffMdlId, player->demoMotId[0]);
    }
    if (M645TimeGet() == 0) {
        M645_MIRROR *mirror = fn_1_164(30, sizeof(M645_MIRROR), fn_1_649C);

        mirror->player = player;
    }
    fn_1_204(obj, fn_1_8F98);
}

/* @@PART2@@ */
void fn_1_BAB0(OMOBJ *obj);
void fn_1_BD94(OMOBJ *obj);
void fn_1_C140(OMOBJ *obj);
void fn_1_C37C(OMOBJ *obj);

void fn_1_8F98(OMOBJ *obj)
{
    M645_PLAYER *player = obj->data;

    fn_1_780C(player);
    if (MgSeqModeGet() == MGSEQ_MODE_FADEIN) {
        player->timer = 0;
        fn_1_204(obj, fn_1_90B4);
        return;
    }
}

void fn_1_90B4(OMOBJ *obj)
{
    M645_PLAYER *player = obj->data;
    Mtx mtx;
    HuVecF pos;
    HuVecF rot;

    Hu3DModelObjMtxGet(player->toolObj->mdlId[0], lbl_1_data_58[player->toolNo], mtx);
    Hu3DMtxTransGet(mtx, &pos);
    Hu3DMtxRotGet(mtx, &rot);
    Hu3DModelPosSetV(player->obj->mdlId[0], &pos);
    Hu3DModelRotSetV(player->obj->mdlId[0], &rot);
    player->pos = pos;
    player->rotY = M_PI + M_PI * (rot.y / -180.0f);
    fn_1_780C(player);
    player->timer++;
    if (player->toolNo == 0) {
        if (player->timer == 1) {
            fn_1_7160(player, 1, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        } else if (player->timer == 91) {
            fn_1_7160(player, 0, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        } else if (player->timer == 101) {
            fn_1_7160(player, 8, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        } else if (player->timer == 146) {
            fn_1_7160(player, 1, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        } else if (player->timer == 191) {
            fn_1_7160(player, 4, 5.0f, HU3D_MOTATTR_NONE, FALSE);
            omVibrate(player->no, 12, 7, 3);
            HuAudFXPlayPan(0x7BF, 64);
        } else if (player->timer == 271) {
            fn_1_7160(player, 1, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        } else if (player->timer == 331) {
            fn_1_7160(player, 0, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        } else if (player->timer == 441) {
            fn_1_7160(player, 2, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        } else if (player->timer == 521) {
            fn_1_7160(player, 9, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
            Hu3DMotionTimeSet(player->obj->mdlId[0], 61.0f);
        } else if (player->timer == 581) {
            fn_1_7160(player, 0, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        }
        if (player->timer == 191) {
            Hu3DMotionSet(player->demoEffMdlId, player->demoMotId[1]);
            Hu3DModelAttrReset(player->demoEffMdlId, HU3D_ATTR_DISPOFF);
        } else if (player->timer == 301) {
            Hu3DMotionSet(player->demoEffMdlId, player->demoMotId[2]);
        } else if (player->timer == 321) {
            Hu3DMotionSet(player->demoEffMdlId, player->demoMotId[3]);
        } else if (player->timer == 401) {
            HuVecF effPos = { 265.0f, 152.0f, -75.0f };

            Hu3DModelAttrSet(player->demoMdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(player->demoEffMdlId, HU3D_ATTR_DISPOFF);
            fn_1_420C(lbl_1_bss_15C->team[player->side], &effPos);
        }
        if (player->timer == 331) {
            Hu3DModelAttrReset(player->demoMdlId, HU3D_MOTATTR_PAUSE);
        }
        if (player->timer >= 191 && player->timer <= 270) {
            s16 mdlId = player->obj->mdlId[2];
            HU3D_PARTICLE *particle = Hu3DData[mdlId].hookData;
            HU3D_PARTICLE_DATA *data = particle->data;
            Mtx itemMtx;
            HuVecF itemPos;
            s32 i;

            Hu3DModelObjMtxGet(player->obj->mdlId[0], CharModelItemHookGet(player->charNo, 4, 0), itemMtx);
            Hu3DMtxTransGet(itemMtx, &itemPos);
            for (i = 0; i < particle->maxCnt; i++, data++) {
                if (data->time < 0) {
                    data->time = 0;
                    data->pos = itemPos;
                    break;
                }
            }
        }
    } else if (player->toolNo == 1) {
        if (player->timer == 1) {
            fn_1_7160(player, 1, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        } else if (player->timer == 101) {
            fn_1_7160(player, 8, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        } else if (player->timer == 146) {
            fn_1_7160(player, 0, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        } else if (player->timer == 251) {
            fn_1_7160(player, 1, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        } else if (player->timer == 321) {
            fn_1_7160(player, 5, 5.0f, HU3D_MOTATTR_NONE, FALSE);
            omVibrate(player->no, 12, 7, 3);
            HuAudFXPlayPan(0x7C0, 64);
        } else if (player->timer == 401) {
            fn_1_7160(player, 0, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        } else if (player->timer == 405) {
            fn_1_7160(player, 9, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
            Hu3DMotionTimeSet(player->obj->mdlId[0], 61.0f);
        } else if (player->timer == 461) {
            fn_1_7160(player, 1, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        } else if (player->timer == 561) {
            fn_1_7160(player, 0, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        }
    }
    if (player->timer == 106) {
        Hu3DModelHookReset(player->obj->mdlId[0]);
    }
    if (player->timer == 135) {
        Hu3DModelPosSet(player->itemMdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(player->itemMdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelHookSet(player->obj->mdlId[0], CharModelItemHookGet(player->charNo, 4, 0), player->itemMdlId);
    } else if (player->timer >= 106 && player->timer <= 135) {
        HuVecF itemPos;
        float t = player->timer - 106;
        float y = 100.0 * sin(M_PI / 30.0 * t);

        Hu3DModelObjPosGet(player->obj->mdlId[0], CharModelItemHookGet(player->charNo, 4, 0), &itemPos);
        itemPos.y += y;
        Hu3DModelPosSetV(player->itemMdlId, &itemPos);
        Hu3DModelRotSet(player->itemMdlId, 20.0f * t, 0.0f, 0.0f);
    }
    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        player->timer = 0;
        fn_1_74C4(player);
        if (GwPlayerConf[player->no].type != 0) {
            fn_1_204(obj, fn_1_AD20);
            return;
        }
        fn_1_204(obj, fn_1_A858);
        return;
    }
}

void fn_1_A858(OMOBJ *obj)
{
    M645_PLAYER *player = obj->data;
    s16 padNo = GwPlayerConf[player->no].padNo;
    HuVecF stick;
    M645_SPHERE sphere;
    s32 i;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        fn_1_7160(player, 0, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        fn_1_204(obj, fn_1_BFCC);
        return;
    }
    fn_1_2B8(&stick, HuPadStkX[padNo] / 56.0f, 0.0f, -HuPadStkY[padNo] / 56.0f);
    if (fn_1_78F4(player, &stick, HuPadBtnDown[padNo] & PAD_BUTTON_A)) {
        fn_1_204(obj, fn_1_B090);
        return;
    }
    for (i = 0; i < 2; i++) {
        sphere.pos = player->pos;
        sphere.pos.y += 40.0f;
        sphere.radius = 40.0f;
        if (fn_1_2178(&sphere, &lbl_1_rodata_70[i]) <= 0.0f) {
            player->ladderNo = (s16)i;
            player->state = 1;
            fn_1_204(obj, fn_1_AB2C);
            return;
        }
    }
}

void fn_1_AB2C(OMOBJ *obj)
{
    M645_PLAYER *player = obj->data;
    HU3D_MODELID mdlId = player->obj->mdlId[0];
    s16 padNo = GwPlayerConf[player->no].padNo;
    HuVecF stick;
    M645_SPHERE sphere;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        fn_1_204(obj, fn_1_BFCC);
        return;
    }
    fn_1_2B8(&stick, HuPadStkX[padNo] / 56.0f, HuPadStkY[padNo] / 56.0f, 0.0f);
    fn_1_80CC(player, &stick);
    sphere.pos = player->pos;
    sphere.pos.y += 40.0f;
    sphere.radius = 40.0f;
    if (fn_1_2178(&sphere, &lbl_1_rodata_70[player->ladderNo]) > 0.0f) {
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        player->state = 0;
        fn_1_204(obj, fn_1_A858);
        return;
    }
}

void fn_1_AD20(OMOBJ *obj)
{
    M645_PLAYER *player = obj->data;
    M645_SPHERE sphere;
    s32 i;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        fn_1_7160(player, 0, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        fn_1_204(obj, fn_1_BFCC);
        return;
    }
    if (lbl_1_rodata_60[GwPlayerConf[player->no].comDif](player)) {
        fn_1_204(obj, fn_1_B090);
        return;
    }
    for (i = 0; i < 2; i++) {
        sphere.pos = player->pos;
        sphere.pos.y += 40.0f;
        sphere.radius = 40.0f;
        if (fn_1_2178(&sphere, &lbl_1_rodata_70[i]) <= 0.0f) {
            player->ladderNo = (s16)i;
            player->state = 1;
            fn_1_204(obj, fn_1_AF3C);
            return;
        }
    }
}

void fn_1_AF3C(OMOBJ *obj)
{
    M645_PLAYER *player = obj->data;
    HU3D_MODELID mdlId = player->obj->mdlId[0];
    M645_SPHERE sphere;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        fn_1_204(obj, fn_1_BFCC);
        return;
    }
    lbl_1_rodata_60[GwPlayerConf[player->no].comDif](player);
    sphere.pos = player->pos;
    sphere.pos.y += 40.0f;
    sphere.radius = 40.0f;
    if (fn_1_2178(&sphere, &lbl_1_rodata_70[player->ladderNo]) > 0.0f) {
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        player->state = 0;
        fn_1_204(obj, fn_1_AD20);
        return;
    }
}

void fn_1_B090(OMOBJ *obj)
{
    M645_PLAYER *player = obj->data;
    HuVecF pos;
    HuVecF dir;
    float dist;
    float speed;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        fn_1_7160(player, 0, 5.0f, HU3D_MOTATTR_LOOP, FALSE);
        fn_1_204(obj, fn_1_BFCC);
        return;
    }
    pos = lbl_1_data_24C[player->panelNo];
    pos.y = player->pos.y;
    pos.z = player->pos.z;
    fn_1_4B8(&dir, &pos, &player->pos);
    dist = fn_1_4F0(&dir, &dir);
    speed = (dist > 8.0f) ? 8.0f : dist;
    if (dist <= 0.01f) {
        fn_1_7160(player, 1, 8.0f, HU3D_MOTATTR_LOOP, FALSE);
        player->rotY = fn_1_72FC(player->rotY, M_PI, 10.0f);
    } else {
        fn_1_7160(player, 2, 8.0f, HU3D_MOTATTR_LOOP, FALSE);
        if (speed > 0.0f) {
            player->rotY = fn_1_72FC(player->rotY, atan2f(dir.x, dir.z), 10.0f);
        }
    }
    player->pos.x += speed * dir.x;
    Hu3DModelPosSetV(player->obj->mdlId[0], &player->pos);
    Hu3DModelRotSet(player->obj->mdlId[0], 0.0f, 180.0f * player->rotY / M_PI, 0.0f);
    fn_1_780C(player);
    if (dist <= 0.01f && fabsf(fabsf(player->rotY) - M_PI) <= 0.1f) {
        player->rotY = 3.1415927f;
        if (player->state == 2) {
            fn_1_4A3C(fn_1_401C(player->side, player->panelNo));
            omVibrate(player->no, 12, 7, 3);
            fn_1_204(obj, fn_1_BAB0);
            return;
        }
        if (player->state == 3) {
            fn_1_4A50(fn_1_401C(player->side, player->panelNo));
            omVibrate(player->no, 12, 7, 3);
            fn_1_204(obj, fn_1_BD94);
            return;
        }
    }
}

void fn_1_BAB0(OMOBJ *obj)
{
    M645_PLAYER *player = obj->data;

    fn_1_7160(player, 4, 8.0f, HU3D_MOTATTR_NONE, TRUE);
    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        fn_1_204(obj, fn_1_BFCC);
        return;
    }
    {
        s16 mdlId = player->obj->mdlId[2];
        HU3D_PARTICLE *particle = Hu3DData[mdlId].hookData;
        HU3D_PARTICLE_DATA *data = particle->data;
        Mtx itemMtx;
        HuVecF itemPos;
        s32 i;

        Hu3DModelObjMtxGet(player->obj->mdlId[0], CharModelItemHookGet(player->charNo, 4, 0), itemMtx);
        Hu3DMtxTransGet(itemMtx, &itemPos);
        for (i = 0; i < particle->maxCnt; i++, data++) {
            if (data->time < 0) {
                data->time = 0;
                data->pos = itemPos;
                break;
            }
        }
    }
    fn_1_780C(player);
    if (fn_1_401C(player->side, player->panelNo)->state == 3) {
        player->state = 0;
        if (GwPlayerConf[player->no].type != 0) {
            fn_1_204(obj, fn_1_AD20);
            return;
        }
        fn_1_204(obj, fn_1_A858);
        return;
    }
}

void fn_1_BD94(OMOBJ *obj)
{
    M645_PLAYER *player = obj->data;

    fn_1_7160(player, 5, 8.0f, HU3D_MOTATTR_NONE, TRUE);
    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        fn_1_204(obj, fn_1_BFCC);
        return;
    }
    fn_1_780C(player);
    if (fn_1_401C(player->side, player->panelNo)->state == 6) {
        player->state = 0;
        if (GwPlayerConf[player->no].type != 0) {
            fn_1_204(obj, fn_1_AD20);
            return;
        }
        fn_1_204(obj, fn_1_A858);
        return;
    }
}

void fn_1_BFCC(OMOBJ *obj)
{
    M645_PLAYER *player = obj->data;

    if (player->state == 1) {
        Hu3DMotionSpeedSet(player->obj->mdlId[0], 0.0f);
    }
    fn_1_780C(player);
    if (MgSeqModeGet() == MGSEQ_MODE_PREWIN) {
        if (player->timer++ > 60 || lbl_1_bss_158 == -1) {
            Hu3DModelAttrSet(player->itemMdlId, HU3D_ATTR_DISPOFF);
            fn_1_204(obj, fn_1_C140);
            return;
        }
    }
}

void fn_1_C140(OMOBJ *obj)
{
    M645_PLAYER *player = obj->data;
    HuVecF pos;

    Hu3DModelPosGet(player->obj->mdlId[0], &pos);
    pos.z = 100.0f;
    Hu3DModelPosSetV(player->obj->mdlId[0], &pos);
    player->pos = pos;
    fn_1_780C(player);
    if (MgSeqModeGet() == MGSEQ_MODE_WINNER) {
        Hu3DModelAttrReset(player->obj->mdlId[0], HU3D_MOTATTR_PAUSE);
        fn_1_780C(player);
        fn_1_204(obj, fn_1_C37C);
        return;
    }
}

void fn_1_C37C(OMOBJ *obj)
{
    M645_PLAYER *player = obj->data;

    if (lbl_1_bss_158 == player->side) {
        fn_1_7160(player, 6, 8.0f, HU3D_MOTATTR_NONE, FALSE);
    } else if (player->state != 1) {
        fn_1_7160(player, 7, 8.0f, HU3D_MOTATTR_NONE, FALSE);
        Hu3DMotionSpeedSet(player->obj->mdlId[0], 1.0f);
    }
    fn_1_780C(player);
}

/* The next node on the shortest way from node to a panel in the given state */
s32 fn_1_C594(M645_PLAYER *player, u32 state, M645_NODE *node, s32 depth, s32 *best, M645_NODE **out, M645_NODE **path)
{
    s32 min = 999;
    M645_NODE *ret = node;
    M645_NODE *sub;
    s32 i;

    *out = NULL;
    for (i = 0; i < depth; i++) {
        if (path[i] == node) {
            return 999;
        }
    }
    path[depth++] = node;
    if (depth >= 16) {
        return 999;
    }
    if (*best < depth) {
        return 999;
    }
    if (depth > 1) {
        if (node->no == fn_1_7088(player->partnerNo)) {
            return 999;
        }
    }
    if (node->no <= 19 && state == fn_1_401C(player->side, node->no)->state && depth < min) {
        min = depth;
        ret = node;
        lbl_1_bss_8 = ret;
    }
    for (i = 0; i < node->num; i++) {
        M645_NODE *next = node->link[i];
        s32 dist = fn_1_C594(player, state, next, depth, best, &sub, path);

        if (dist < min) {
            min = dist;
            ret = next;
            lbl_1_bss_8 = ret;
        }
    }
    *out = ret;
    if (min == 999) {
        return 999;
    }
    if (*best > min) {
        *best = min;
    }
    return min;
}

M645_NODE *fn_1_C854(M645_PLAYER *player, u32 state, M645_NODE *node)
{
    M645_NODE *ret = NULL;
    s32 depth = 0;
    s32 best = 100;
    M645_NODE *out;
    M645_NODE *path[16];
    s32 dist;

    dist = fn_1_C594(player, state, node, depth, &best, &out, path);
    if (dist < 999) {
        ret = out;
    }
    return ret;
}

/* The next node on the shortest way from node to target */
s32 fn_1_C8D8(M645_PLAYER *player, M645_NODE *target, M645_NODE *node, s32 depth, s32 *best, M645_NODE **out, M645_NODE **path)
{
    s32 min = 999;
    M645_NODE *ret = node;
    M645_NODE *sub;
    s32 i;

    *out = NULL;
    for (i = 0; i < depth; i++) {
        if (path[i] == node) {
            return 999;
        }
    }
    path[depth++] = node;
    if (depth >= 16) {
        return 999;
    }
    if (*best < depth) {
        return 999;
    }
    if (depth > 1) {
        if (node->no == fn_1_7088(player->partnerNo)) {
            return 999;
        }
    }
    if (node == target && depth < min) {
        min = depth;
        ret = node;
    }
    for (i = 0; i < node->num; i++) {
        M645_NODE *next = node->link[i];
        s32 dist = fn_1_C8D8(player, target, next, depth, best, &sub, path);

        if (dist < min) {
            min = dist;
            ret = next;
        }
    }
    *out = ret;
    if (min == 999) {
        return 999;
    }
    if (*best > min) {
        *best = min;
    }
    return min;
}

M645_NODE *fn_1_CB18(M645_PLAYER *player, M645_NODE *target, M645_NODE *node, s32 *distOut)
{
    M645_NODE *ret = NULL;
    s32 depth = 0;
    s32 best = 100;
    M645_NODE *out;
    M645_NODE *path[16];
    s32 dist;

    dist = fn_1_C8D8(player, target, node, depth, &best, &out, path);
    if (dist < 999) {
        ret = out;
        *distOut = dist;
    }
    return ret;
}

/* TRUE when the panels around node are clean (state 6) enough for the row's partition kind (lbl_1_bss_138) */
BOOL fn_1_CBAC(M645_PLAYER *player, M645_NODE *node)
{
    if (fn_1_2984(node->no / 5) == 1 && node->no % 5 == 3 && fn_1_401C(player->side, node->no - 1)->state == 6
        && fn_1_401C(player->side, node->no)->state == 6) {
        return TRUE;
    }
    if (fn_1_2984(node->no / 5) == 2 && node->no % 5 == 1 && fn_1_401C(player->side, node->no + 1)->state == 6
        && fn_1_401C(player->side, node->no)->state == 6) {
        return TRUE;
    }
    if ((fn_1_2984(node->no / 5) == 1 || fn_1_2984(node->no / 5) == 2) && node->no % 5 == 2
        && fn_1_401C(player->side, node->no)->state == 6) {
        return TRUE;
    }
    if ((node->no >= 21 && node->no <= 23) || (node->no % 5 >= 1 && node->no % 5 <= 3)) {
        if (node->no / 5 != fn_1_7088(player->partnerNo) / 5 && fn_1_2984(node->no / 5) == 0
            && (node->no >= 20 || fn_1_401C(player->side, node->no)->state == 6)) {
            return TRUE;
        }
    }
    if (node->no / 5 != fn_1_7088(player->partnerNo) / 5 && fn_1_2984(node->no / 5) == 1 && node->no % 5 == 1
        && fn_1_401C(player->side, node->no)->state == 6) {
        return TRUE;
    }
    if (node->no / 5 != fn_1_7088(player->partnerNo) / 5 && fn_1_2984(node->no / 5) == 2 && node->no % 5 == 3
        && fn_1_401C(player->side, node->no)->state == 6) {
        return TRUE;
    }
    return FALSE;
}

/* The next node on the shortest way from node to one fn_1_CBAC accepts */
s32 fn_1_D5C4(M645_PLAYER *player, M645_NODE *node, s32 depth, s32 *best, M645_NODE **out, M645_NODE **path)
{
    s32 min = 999;
    M645_NODE *ret = node;
    M645_NODE *sub;
    s32 i;

    *out = NULL;
    for (i = 0; i < depth; i++) {
        if (path[i] == node) {
            return 999;
        }
    }
    path[depth++] = node;
    if (depth >= 16) {
        return 999;
    }
    if (*best < depth) {
        return 999;
    }
    if (depth > 1) {
        if (node->no == fn_1_7088(player->partnerNo)) {
            return 999;
        }
    }
    if (fn_1_CBAC(player, node) && depth < min) {
        min = depth;
        ret = node;
        lbl_1_bss_8 = ret;
    }
    for (i = 0; i < node->num; i++) {
        M645_NODE *next = node->link[i];
        s32 dist = fn_1_D5C4(player, next, depth, best, &sub, path);

        if (dist < min) {
            min = dist;
            ret = next;
            lbl_1_bss_8 = ret;
        }
    }
    *out = ret;
    if (min == 999) {
        return 999;
    }
    if (min < *best) {
        *best = min;
    }
    return min;
}

M645_NODE *fn_1_D820(M645_PLAYER *player, M645_NODE *node)
{
    M645_NODE *ret = NULL;
    s32 depth = 0;
    s32 best = 100;
    M645_NODE *out;
    M645_NODE *path[16];
    s32 dist;

    if (fn_1_CBAC(player, node)) {
        return node;
    }
    dist = fn_1_D5C4(player, node, depth, &best, &out, path);
    if (dist < 999) {
        ret = out;
    }
    return ret;
}

/* The stick that takes the player from node cur to node next */
void fn_1_D8B0(HuVecF *stick, M645_NODE *cur, M645_NODE *next, M645_PLAYER *player)
{
    if (next) {
        if (player->state == 0) {
            if (cur == next) {
                float dist;
                float speed;

                dist = fabsf(lbl_1_data_24C[cur->no].x - player->pos.x);
                speed = (8.0f < dist) ? 1.0f : dist / 8.0f;
                if (dist < 10.0f) {
                    stick->x = 0.0f;
                } else {
                    stick->x = (lbl_1_data_24C[cur->no].x > player->pos.x) ? speed : -speed;
                }
            } else if (cur->no / 5 == next->no / 5) {
                if (cur->no > next->no) {
                    stick->x = -1.0f;
                } else {
                    stick->x = 1.0f;
                }
            } else if (cur->no % 5 == 1) {
                stick->x = -1.0f;
            } else if (cur->no % 5 == 3) {
                stick->x = 1.0f;
            }
        } else if (player->state == 1) {
            if (cur->no / 5 < next->no / 5) {
                stick->y = -1.0f;
            } else if (cur->no / 5 > next->no / 5) {
                stick->y = 1.0f;
            } else {
                float speed;

                speed = fabsf(player->pos.y - lbl_1_rodata_A0[player->row]) / 8.0f;
                if (speed > 1.0f) {
                    speed = 1.0f;
                }
                if (player->pos.y > lbl_1_rodata_A0[player->row]) {
                    stick->y = -speed;
                } else if (player->pos.y < lbl_1_rodata_A0[player->row]) {
                    stick->y = speed;
                }
            }
            if (fabsf(player->pos.y - lbl_1_rodata_A0[player->row]) <= 5.0f) {
                if (cur->no % 5 < next->no % 5) {
                    stick->x = 1.0f;
                } else if (cur->no % 5 > next->no % 5) {
                    stick->x = -1.0f;
                }
            }
        }
        fn_1_4F0(stick, stick);
    }
}

/* Two players of a side on the same node: send this one away from its partner */
void fn_1_DE48(M645_PLAYER *player)
{
    if (fn_1_7088(player->no) == fn_1_7088(player->partnerNo)) {
        M645_PLAYER *partner = fn_1_29B4(player->partnerNo);

        if (player->state == 1) {
            if (player->ladderNo == 0) {
                if (player->pos.y > partner->pos.y) {
                    player->nextNode = player->goalNode = fn_1_2970(0);
                } else {
                    player->nextNode = player->goalNode = fn_1_2970(20);
                }
            } else if (player->ladderNo == 1) {
                if (player->pos.y > partner->pos.y) {
                    player->nextNode = player->goalNode = fn_1_2970(4);
                } else {
                    player->nextNode = player->goalNode = fn_1_2970(24);
                }
            }
        } else if (player->pos.x > partner->pos.x) {
            player->nextNode = player->goalNode = fn_1_2970(fn_1_7088(player->no) + 1);
        } else {
            player->nextNode = player->goalNode = fn_1_2970(fn_1_7088(player->no) - 1);
        }
    }
}

s32 fn_1_E320(M645_PLAYER *player)
{
    HuVecF stick = { 0.0f, 0.0f, 0.0f };
    s32 action = FALSE;
    s32 i;
    s32 no;
    s32 num = 0;
    M645_NODE *node;

    if (--player->comWait < 0) {
        player->comWait = 0;
    }
    for (i = 0; i < 25; i++) {
        if (fn_1_401C(player->side, i)->state == 0) {
            num++;
        }
    }
    no = fn_1_7088(player->no);
    node = fn_1_2970(no);
    fn_1_DE48(player);
    if (player->toolNo == 0) {
        if (num == 0) {
            if (!player->nextNode) {
                player->nextNode = fn_1_D820(player, node);
            }
            if (player->nextNode) {
                fn_1_D8B0(&stick, node, player->nextNode, player);
            }
        } else {
            if (player->comWait == 0) {
                player->nextNode = fn_1_C854(player, 0, node);
                player->comWait = 60;
            }
            if (player->nextNode) {
                fn_1_D8B0(&stick, node, player->nextNode, player);
                if (player->nextNode == node) {
                    action = TRUE;
                }
            } else {
                player->nextNode = fn_1_D820(player, node);
                if (player->nextNode) {
                    fn_1_D8B0(&stick, node, player->nextNode, player);
                }
            }
        }
    } else if (player->toolNo == 1) {
        if (player->comWait == 0) {
            player->nextNode = fn_1_C854(player, 3, node);
            player->comWait = 60;
        }
        if (player->nextNode) {
            fn_1_D8B0(&stick, node, player->nextNode, player);
            if (node == player->nextNode) {
                action = TRUE;
            }
        } else {
            player->nextNode = fn_1_D820(player, node);
            if (player->nextNode) {
                fn_1_D8B0(&stick, node, player->nextNode, player);
            }
        }
    }
    if (player->state == 0) {
        action = fn_1_78F4(player, &stick, action);
    } else if (player->state == 1) {
        fn_1_80CC(player, &stick);
    }
    if ((player->nextNode == node && fabs(lbl_1_data_24C[node->no].x - player->pos.x) < 10.0)
        || no == fn_1_7088(player->partnerNo) || player->hitF) {
        player->nextNode = NULL;
        player->comWait = 0;
    }
    if ((player->goalNode == node && fabs(lbl_1_data_24C[node->no].x - player->pos.x) < 10.0)
        || no == fn_1_7088(player->partnerNo) || player->hitF) {
        player->goalNode = NULL;
        player->nextNode = NULL;
    }
    return action;
}

s32 fn_1_EB84(M645_PLAYER *player)
{
    HuVecF stick = { 0.0f, 0.0f, 0.0f };
    s32 i;
    s32 action = FALSE;
    s32 no;
    s32 num = 0;
    M645_NODE *node;
    s32 x;
    s32 y;
    s32 dist;

    for (i = 0; i < 25; i++) {
        if (fn_1_401C(player->side, i)->state == 0) {
            num++;
        }
    }
    no = fn_1_7088(player->no);
    node = fn_1_2970(no);
    fn_1_DE48(player);
    x = rand8() % 3 + 1;
    y = rand8() % 4;
    if (!player->goalNode) {
        player->goalNode = fn_1_2970(x + y * 5);
    }
    if (player->goalNode) {
        if (!player->nextNode) {
            player->nextNode = fn_1_CB18(player, player->goalNode, node, &dist);
        }
        if (player->nextNode) {
            fn_1_D8B0(&stick, node, player->nextNode, player);
            if (node == player->nextNode) {
                action = TRUE;
            }
        } else {
            player->goalNode = NULL;
        }
    } else {
        player->nextNode = NULL;
    }
    if (player->state == 0) {
        action = fn_1_78F4(player, &stick, action);
    } else if (player->state == 1) {
        fn_1_80CC(player, &stick);
    }
    if ((player->nextNode == node && fabs(lbl_1_data_24C[node->no].x - player->pos.x) < 10.0)
        || no == fn_1_7088(player->partnerNo) || player->hitF) {
        player->nextNode = NULL;
    }
    if ((player->goalNode == node && fabs(lbl_1_data_24C[node->no].x - player->pos.x) < 10.0)
        || no == fn_1_7088(player->partnerNo) || player->hitF) {
        player->goalNode = NULL;
        player->nextNode = NULL;
    }
    return action;
}

s32 fn_1_F1BC(M645_PLAYER *player)
{
    HuVecF stick = { 0.0f, 0.0f, 0.0f };
    s32 action = FALSE;
    s32 no = fn_1_7088(player->no);
    M645_NODE *node = fn_1_2970(no);
    s32 i;

    fn_1_DE48(player);
    if (player->toolNo == 0) {
        s32 num = 0;
        s32 list[25];
        s32 dist;

        for (i = 0; i < 25; i++) {
            if (fn_1_401C(player->side, i)->state == 0) {
                list[num] = i;
                num++;
            }
        }
        if (num == 0) {
            action = fn_1_EB84(player);
            return action;
        }
        if (!player->goalNode) {
            player->goalNode = fn_1_2970(list[rand8() % num]);
        }
        if (player->goalNode) {
            if (!player->nextNode) {
                player->nextNode = fn_1_CB18(player, player->goalNode, node, &dist);
            }
            if (player->nextNode) {
                fn_1_D8B0(&stick, node, player->nextNode, player);
                if (node == player->nextNode) {
                    action = TRUE;
                }
            } else {
                player->goalNode = NULL;
                action = fn_1_EB84(player);
                return action;
            }
        } else {
            action = fn_1_EB84(player);
            return action;
        }
    } else if (player->toolNo == 1) {
        s32 num = 0;
        s32 list[25];
        s32 dist;

        for (i = 0; i < 25; i++) {
            if (fn_1_401C(player->side, i)->state == 3) {
                list[num] = i;
                num++;
            }
        }
        if (num == 0) {
            action = fn_1_EB84(player);
            return action;
        }
        if (!player->goalNode) {
            player->goalNode = fn_1_2970(list[rand8() % num]);
        }
        if (player->goalNode) {
            if (!player->nextNode) {
                player->nextNode = fn_1_CB18(player, player->goalNode, node, &dist);
            }
            if (player->nextNode) {
                fn_1_D8B0(&stick, node, player->nextNode, player);
                if (node == player->nextNode) {
                    action = TRUE;
                }
            } else {
                player->goalNode = NULL;
                action = fn_1_EB84(player);
                return action;
            }
        } else {
            action = fn_1_EB84(player);
            return action;
        }
    }
    if (player->state == 0) {
        action = fn_1_78F4(player, &stick, action);
    } else if (player->state == 1) {
        fn_1_80CC(player, &stick);
    }
    if ((player->nextNode == node && fabs(lbl_1_data_24C[node->no].x - player->pos.x) < 10.0)
        || no == fn_1_7088(player->partnerNo) || player->hitF) {
        if (rand8() % 2 == 0) {
            player->goalNode = NULL;
        }
        player->nextNode = NULL;
    }
    if ((player->goalNode == node && fabs(lbl_1_data_24C[node->no].x - player->pos.x) < 10.0)
        || no == fn_1_7088(player->partnerNo)) {
        player->goalNode = NULL;
    }
    return action;
}

s32 fn_1_FA1C(M645_PLAYER *player)
{
    s32 time[2] = { 180, 180 };
    s32 action;

    if (player->state == 0 || player->state == 1) {
        player->comTimer++;
    }
    if (player->comTimer > time[player->comMode]) {
        player->comTimer = 0;
        player->comMode = (player->comMode + 1) % 2;
    }
    if (player->comMode == 0) {
        action = fn_1_E320(player);
    } else {
        action = fn_1_F1BC(player);
    }
    return action;
}

s32 fn_1_FAF8(M645_PLAYER *player)
{
    s32 time[3] = { 180, 360, 60 };
    s32 action;

    if (player->state == 0 || player->state == 1) {
        player->comTimer++;
    }
    if (player->comTimer > time[player->comMode]) {
        player->comTimer = 0;
        player->comMode = (player->comMode + 1) % 3;
    }
    if (player->comMode == 0) {
        action = fn_1_F1BC(player);
    } else if (player->comMode == 1) {
        action = fn_1_E320(player);
    } else {
        action = fn_1_EB84(player);
    }
    return action;
}

s32 fn_1_FC04(M645_PLAYER *player)
{
    s32 time[2] = { 180, 180 };
    s32 action;

    if (player->state == 0 || player->state == 1) {
        player->comTimer++;
    }
    if (player->comTimer > time[player->comMode]) {
        player->comTimer = 0;
        player->comMode = (player->comMode + 1) % 2;
    }
    if (player->comMode == 0) {
        action = fn_1_F1BC(player);
    } else {
        action = fn_1_EB84(player);
    }
    return action;
}

/* @@END@@ */
