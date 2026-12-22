/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics */
#define _MATH_H
#include "REL/m615DLL/m615.h"
#include "string.h"

#include "datadir_enum.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double tan(double x);
double atan2(double y, double x);
double fmod(double x, double y);
int rand8(void);

static inline double fabs(double x)
{
    return __fabs(x);
}

static inline float fabsf(float x)
{
    return fabs(x);
}

static inline float absf(float x)
{
    return (float)fabs((double)x);
}

static inline float atan2f(float y, float x)
{
    return atan2(y, x);
}

static inline float tanf(float x)
{
    return (float)tan((double)x);
}

static inline float fmodf(float x, float m)
{
    return (float)fmod((double)x, (double)m);
}

typedef s32 (*M615_COMFUNC)(M615_PLAYER *work, s32 *stkX);

/* .bss comes out in reverse definition order */
M615_HITLIST *lbl_1_bss_48;
M615_PLAYER *lbl_1_bss_38[4];
M615_BALL *lbl_1_bss_2C[M615_BALL_MAX];
s32 lbl_1_bss_1C[4];
s32 lbl_1_bss_C[4];
s32 lbl_1_bss_8;

unsigned int lbl_1_data_28[2][3] = {
    { DATANUM(DATA_m615, 0x03), DATANUM(DATA_m615, 0x00), DATANUM(DATA_m615, 0x02) },
    { DATANUM(DATA_m615, 0x04), DATANUM(DATA_m615, 0x00), DATANUM(DATA_m615, 0x02) },
};

unsigned int lbl_1_data_40[17] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mariomot, 0x05),
    DATANUM(DATA_mariomot, 0x38),
    DATANUM(DATA_mariomot, 0x08),
    DATANUM(DATA_mariomot, 0x0A),
    DATANUM(DATA_mariomot, 0x09),
    DATANUM(DATA_mariomot, 0x0F),
    DATANUM(DATA_mariomot, 0x10),
    DATANUM(DATA_mariomot, 0x11),
    DATANUM(DATA_mariomot, 0x12),
    DATANUM(DATA_mariomot, 0x06),
    DATANUM(DATA_mariomot, 0x07),
    0,
};

/* Start position of the players */
HuVecF lbl_1_data_84[4] = {
    { -480.0f, 0.0f, 0.0f },
    { -215.0f, 0.0f, 0.0f },
    { 215.0f, 0.0f, 0.0f },
    { 480.0f, 0.0f, 0.0f },
};

/* Position of the score boxes */
HuVecF lbl_1_data_B4[4] = {
    { 55.0f, 59.0f, 0.0f },
    { 175.0f, 59.0f, 0.0f },
    { 401.0f, 59.0f, 0.0f },
    { 521.0f, 59.0f, 0.0f },
};

/* Blocks of the wall */
M615_BLOCKDATA lbl_1_data_E4[M615_BLOCK_MAX] = {
    { { -936.65f, 85.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } },
    { { -936.65f, 255.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } },
    { { -936.65f, 425.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } },
    { { -936.65f, 595.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } },
    { { -936.65f, 765.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } },
    { { -936.65f, 935.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } },
    { { -936.65f, 1105.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } },
    { { -936.65f, 1275.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -766.65f, 1275.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
    { { -596.65f, 1275.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
    { { -426.65f, 1275.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
    { { -256.65f, 1275.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
    { { -86.65f, 1275.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
    { { 83.35f, 1275.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
    { { 253.35f, 1275.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
    { { 423.35f, 1275.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
    { { 593.35f, 1275.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
    { { 763.35f, 1275.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
    { { 936.65f, 1275.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 936.65f, 1105.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } },
    { { 936.65f, 935.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } },
    { { 936.65f, 765.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } },
    { { 936.65f, 595.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } },
    { { 936.65f, 425.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } },
    { { 936.65f, 255.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } },
    { { 936.65f, 85.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } },
};

/* Colour by character */
const GXColor lbl_1_rodata_B8[14] = {
    { 254, 0, 0, 255 },
    { 1, 0, 254, 255 },
    { 237, 0, 140, 255 },
    { 0, 255, 1, 255 },
    { 125, 0, 190, 255 },
    { 255, 255, 0, 255 },
    { 80, 80, 80, 255 },
    { 255, 255, 255, 255 },
    { 1, 255, 255, 255 },
    { 0, 166, 82, 255 },
    { 255, 81, 160, 255 },
    { 255, 96, 22, 255 },
    { 255, 96, 22, 255 },
    { 255, 96, 22, 255 },
};

/* Start position of the balls */
const HuVecF lbl_1_rodata_F0[M615_BALL_MAX] = {
    { 0.0f, 420.0f, 0.0f },
    { 0.0f, 700.0f, 0.0f },
    { 0.0f, 980.0f, 0.0f },
};

/* Computer player by difficulty */
const M615_COMFUNC lbl_1_rodata_114[4] = {
    fn_1_F170,
    fn_1_F2D4,
    fn_1_F554,
    fn_1_F938,
};

M615_PLAYER *fn_1_9500(s32 no)
{
    return lbl_1_bss_38[no];
}

M615_BALL *fn_1_9518(s32 no)
{
    return lbl_1_bss_2C[no];
}

void fn_1_9530(s32 *team)
{
    s32 grpPlayer[4] = { -1, -1, -1, -1 };
    s32 i;

    for (i = 0; i < 4; i++) {
        grpPlayer[GwPlayerConf[i].grpNo] = i;
    }
    if (grpPlayer[0] == -1 || grpPlayer[1] == -1 || grpPlayer[2] == -1 || grpPlayer[3] == -1) {
        for (i = 0; i < 4; i++) {
            team[i] = i;
        }
    } else {
        for (i = 0; i < 4; i++) {
            team[i] = GwPlayerConf[i].grpNo;
        }
    }
}

void fn_1_9620(OMOBJ *obj)
{
    M615_WORK *work = obj->data;
    s32 team[4];
    s32 i;

    work->streamNo = -1;
    fn_1_9530(team);
    fn_1_2F0(10, sizeof(M615_STAGE), fn_1_A010);
    fn_1_2F0(200, sizeof(M615_CAMERA), fn_1_CAC4);
    fn_1_2F0(20, sizeof(M615_BALLMAN), fn_1_AB58);
    fn_1_2F0(30, M615_BLOCK_MAX * sizeof(M615_BLOCK), fn_1_A468);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_38[i] = fn_1_2F0(30, sizeof(M615_PLAYER), fn_1_DA90);
        lbl_1_bss_38[i]->no = (s16)i;
        lbl_1_bss_38[i]->posNo = (s16)team[i];
    }
    fn_1_2F0(40, sizeof(M615_PLAYERMAN), fn_1_D708);
    for (i = 0; i < 4; i++) {
        M615_SCORE *score = fn_1_2F0(20, sizeof(M615_SCORE), fn_1_D118);
        score->no = (s16)i;
        score->posNo = (s16)team[i];
    }
    CharEffectLayerSet(5);
    fn_1_390(obj, fn_1_9884);
}

void fn_1_9884(OMOBJ *obj)
{
    M615_WORK *work = obj->data;

    if (MgSeqModeGet() == 2) {
        MgSeqModeChangeOff();
        work->timer = 0;
        fn_1_390(obj, fn_1_98E4);
        return;
    }
}

void fn_1_98E4(OMOBJ *obj)
{
    M615_WORK *work = obj->data;

    if (work->timer++ >= 120) {
        MgSeqModeNext();
        MgSeqModeChangeOn();
        fn_1_390(obj, fn_1_9948);
        return;
    }
}

void fn_1_9948(OMOBJ *obj)
{
    M615_WORK *work = obj->data;

    if (work->streamNo == -1 && (GameMesStatGet(MgSeqGameMesIdGet()) & 0x10)) {
        work->streamNo = HuAudSStreamPlay(73);
    }
    if (MgSeqModeGet() == 5) {
        fn_1_390(obj, fn_1_99D0);
        return;
    }
}

void fn_1_99D0(OMOBJ *obj)
{
    M615_WORK *work = obj->data;

    if (MgSeqModeGet() == 6) {
        s32 i;
        s32 max = lbl_1_bss_1C[0];
        s32 winner[4] = { -1, -1, -1, -1 };
        s32 num = 0;

        for (i = 1; i < 4; i++) {
            if (max < lbl_1_bss_1C[i]) {
                max = lbl_1_bss_1C[i];
            }
        }
        for (i = 0; i < 4; i++) {
            lbl_1_bss_C[i] = (max == lbl_1_bss_1C[i]) ? 1 : -1;
            if (max == 0) {
                lbl_1_bss_C[i] = 0;
            }
        }
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_C[i] == 1) {
                winner[num++] = fn_1_9500(i)->charNo;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[i].mgCoinBonus = 10;
                }
            }
        }
        if (_CheckFlag(FLAG_INST_DECA)) {
            for (i = 0; i < 4; i++) {
                GWMgScoreSet(i, lbl_1_bss_1C[i]);
            }
        } else {
            MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
        }
        if (work->streamNo != -1) {
            HuAudSStreamFadeOut(work->streamNo, 100);
        }
        fn_1_390(obj, fn_1_9C28);
        return;
    }
}

void fn_1_9C28(OMOBJ *obj)
{
    M615_WORK *work = obj->data;

    if (_CheckFlag(FLAG_INST_DECA) && MgSeqModeGet() != 6) {
        MgSeqModeSet(9);
        fn_1_390(obj, NULL);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_390(obj, fn_1_9CDC);
        return;
    }
    if (lbl_1_bss_8 == 5) {
        MgSeqModeNext();
        fn_1_390(obj, fn_1_9CDC);
        return;
    }
}

void fn_1_9CDC(OMOBJ *obj)
{
    M615_WORK *work = obj->data;

    fn_1_390(obj, NULL);
}

s32 fn_1_9D18(HSF_OBJECT *obj)
{
    HSF_BUFFER *vertex = obj->mesh.vertex;
    HSF_BUFFER *face = obj->mesh.face;

    return face->count;
}

void fn_1_9D3C(HSF_OBJECT *obj, s32 no, M615_TRI *tri)
{
    HSF_BUFFER *vertex = obj->mesh.vertex;
    HSF_BUFFER *faceBuf = obj->mesh.face;
    HSF_FACE *face = &((HSF_FACE *)faceBuf->data)[no];

    tri->origin = ((HuVecF *)vertex->data)[face->index[0].vertex];
    fn_1_644(&tri->edge0, &((HuVecF *)vertex->data)[face->index[1].vertex], &((HuVecF *)vertex->data)[face->index[0].vertex]);
    fn_1_644(&tri->edge1, &((HuVecF *)vertex->data)[face->index[2].vertex], &((HuVecF *)vertex->data)[face->index[0].vertex]);
}

void fn_1_9E04(M615_HITLIST *list, HSF_OBJECT *obj, s32 no, s32 hitNo)
{
    HSF_BUFFER *vertex = obj->mesh.vertex;
    HSF_BUFFER *faceBuf = obj->mesh.face;
    HSF_FACE *face = &((HSF_FACE *)faceBuf->data)[no];
    M615_HIT *hit = fn_1_9228(list, hitNo);

    if (face->type == 3) {
        hit->type = M615_HIT_RECT;
        hit->shape.rect.origin = ((HuVecF *)vertex->data)[face->index[0].vertex];
        fn_1_644(&hit->shape.rect.edge0, &((HuVecF *)vertex->data)[face->index[1].vertex], &((HuVecF *)vertex->data)[face->index[0].vertex]);
        fn_1_644(&hit->shape.rect.edge1, &((HuVecF *)vertex->data)[face->index[2].vertex], &((HuVecF *)vertex->data)[face->index[0].vertex]);
        hit->normal = *(HuVecF *)face->nbt;
        fn_1_BC4(&hit->box, &hit->shape.rect);
    } else if (face->type == 2) {
        hit->type = M615_HIT_TRI;
        hit->shape.tri.origin = ((HuVecF *)vertex->data)[face->index[0].vertex];
        fn_1_644(&hit->shape.tri.edge0, &((HuVecF *)vertex->data)[face->index[1].vertex], &((HuVecF *)vertex->data)[face->index[0].vertex]);
        fn_1_644(&hit->shape.tri.edge1, &((HuVecF *)vertex->data)[face->index[2].vertex], &((HuVecF *)vertex->data)[face->index[0].vertex]);
        hit->normal = *(HuVecF *)face->nbt;
        fn_1_E38(&hit->box, &hit->shape.tri);
    }
}

void fn_1_9FCC(HSF_OBJECT *obj, s32 no, HuVecF *normal)
{
    HSF_BUFFER *faceBuf = obj->mesh.face;
    HSF_FACE *face = &((HSF_FACE *)faceBuf->data)[no];

    *normal = *(HuVecF *)face->nbt;
}

void fn_1_A010(OMOBJ *obj)
{
    M615_STAGE *work = obj->data;
    s32 i;
    s32 hitNo;
    s32 lightNo;
    s32 hitNum;
    s32 k;

    work->obj = omAddObjEx(lbl_1_bss_4, 0x7FDA, 3, 0, OM_GRP_NONE, NULL);
    for (k = 0; k < 3; k++) {
        work->obj->mdlId[k] = Hu3DModelCreateData(lbl_1_data_28[(GWMgTimeGet() == 0) ? 0 : 1][k]);
    }
    Hu3DModelLayerSet(work->obj->mdlId[0], 1);
    lightNo = Hu3DModelLightInfoSet(work->obj->mdlId[0], TRUE);
    Hu3DModelShadowMapSet(work->obj->mdlId[0]);
    Hu3DModelAttrSet(work->obj->mdlId[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->obj->mdlId[2], HU3D_ATTR_DISPOFF);
    MgActorColMapInit(&work->obj->mdlId[1], 2, 128);
    hitNo = 0;
    {
        HSF_OBJECT *colObj[3] = { NULL, NULL, NULL };

        colObj[0] = Hu3DModelObjPtrGet(work->obj->mdlId[1], "6xx_tatake-colA");
        colObj[2] = Hu3DModelObjPtrGet(work->obj->mdlId[2], "6xx_tatake-colC");
        hitNum = fn_1_9D18(colObj[0]) + fn_1_9D18(colObj[2]);
        fn_1_9140(&lbl_1_bss_48, hitNum);
        for (i = 0; i < 3; i++) {
            if (colObj[i]) {
                s32 j;

                for (j = 0; j < fn_1_9D18(colObj[i]); j++) {
                    fn_1_9E04(lbl_1_bss_48, colObj[i], j, hitNo);
                    hitNo++;
                }
            }
        }
    }
    fn_1_390(obj, fn_1_A454);
}

void fn_1_A454(OMOBJ *obj)
{
    M615_STAGE *work = obj->data;
}

void fn_1_A468(OMOBJ *obj)
{
    M615_BLOCK *work = obj->data;
    s32 i;
    HU3D_MODELID mdlId;

    mdlId = Hu3DModelCreateData((GWMgTimeGet() == 0) ? DATANUM(DATA_m615, 0x06) : DATANUM(DATA_m615, 0x07));
    work[0].mdlId = mdlId;
    for (i = 1; i < M615_BLOCK_MAX; i++) {
        work[i].mdlId = Hu3DModelLink(mdlId);
    }
    for (i = 0; i < M615_BLOCK_MAX; i++) {
        Hu3DModelLayerSet(work[i].mdlId, 5);
        Hu3DModelPosSetV(work[i].mdlId, &lbl_1_data_E4[i].pos);
        work[i].obb.center = lbl_1_data_E4[i].pos;
        fn_1_444(&work[i].obb.axis[0], 1.0f, 0.0f, 0.0f);
        fn_1_444(&work[i].obb.axis[1], 0.0f, 1.0f, 0.0f);
        fn_1_444(&work[i].obb.axis[2], 0.0f, 0.0f, 1.0f);
        work[i].obb.ext[0] = 87.0f;
        work[i].obb.ext[1] = 84.0f;
        work[i].obb.ext[2] = 190.0f;
        fn_1_109C(&work[i].box, &work[i].obb);
        work[i].open = 1.0f;
    }
    fn_1_390(obj, fn_1_A6A4);
}

void fn_1_A6A4(OMOBJ *obj)
{
    M615_BLOCK *work = obj->data;
    s32 i;
    s32 j;

    for (i = 0; i < M615_BALL_MAX; i++) {
        M615_BALL *ball = fn_1_9518(i);
        M615_CAPSULE capsule;
        M615_BOX box;

        if (0.0f == fn_1_574(&ball->dir)) {
            fn_1_444(&capsule.seg.dir, sin(ball->angle), cos(ball->angle), 0.0f);
        } else {
            capsule.seg.dir = ball->dir;
        }
        fn_1_85C(&capsule.seg.dir, &capsule.seg.dir, ball->speed);
        fn_1_60C(&capsule.seg.dir, &capsule.seg.dir, &ball->push);
        capsule.seg.origin = ball->pos;
        capsule.radius = 100.0f;
        fn_1_A0C(&box, &capsule);
        for (j = 0; j < M615_BLOCK_MAX; j++) {
            if (fn_1_1478(&box, &work[j].box)) {
                if (fn_1_8D08(&capsule.seg, &work[j].obb, NULL, NULL, NULL, NULL) <= capsule.radius * capsule.radius) {
                    work[j].open = 0.0f;
                }
            }
        }
    }
    for (j = 0; j < M615_BLOCK_MAX; j++) {
        float power;
        HuVecF pos;

        work[j].open += (1.0f - work[j].open) / 5.0f;
        power = 1.0f - work[j].open;
        pos = lbl_1_data_E4[j].pos;
        pos.x += power * (100.0f * lbl_1_data_E4[j].dir.x);
        pos.y += power * (100.0f * lbl_1_data_E4[j].dir.y);
        pos.z += power * (100.0f * lbl_1_data_E4[j].dir.z);
        Hu3DModelPosSetV(work[j].mdlId, &pos);
    }
    if (MgSeqModeGet() == 6) {
        fn_1_390(obj, fn_1_A9C8);
        return;
    }
}

void fn_1_A9C8(OMOBJ *obj)
{
    M615_BLOCK *work = obj->data;
    s32 i;

    for (i = 0; i < M615_BLOCK_MAX; i++) {
        float power;
        HuVecF pos;

        work[i].open += (1.0f - work[i].open) / 10.0f;
        power = 1.0f - work[i].open;
        pos = lbl_1_data_E4[i].pos;
        pos.x += power * (50.0f * lbl_1_data_E4[i].dir.x);
        pos.y += power * (50.0f * lbl_1_data_E4[i].dir.y);
        pos.z += power * (50.0f * lbl_1_data_E4[i].dir.z);
        Hu3DModelPosSetV(work[i].mdlId, &pos);
    }
}

void fn_1_AB58(OMOBJ *obj)
{
    M615_BALLMAN *work = obj->data;
    s32 i;

    for (i = 0; i < M615_BALL_MAX; i++) {
        lbl_1_bss_2C[i] = fn_1_2F0(10, sizeof(M615_BALL), fn_1_B71C);
        lbl_1_bss_2C[i]->no = i;
    }
    fn_1_390(obj, fn_1_ABF4);
}

void fn_1_ABF4(OMOBJ *obj)
{
    M615_BALLMAN *work = obj->data;
    s32 i;
    s32 j;

    for (i = 0; i < M615_BALL_MAX; i++) {
        M615_BALL *ball = fn_1_9518(i);
        HuVecF dir;
        M615_SPHERE sphere;

        sphere.pos = ball->pos;
        sphere.radius = 100.0f;
        fn_1_444(&ball->push, 0.0f, 0.0f, 0.0f);
        fn_1_444(&ball->dir, 0.0f, 0.0f, 0.0f);
        fn_1_444(&dir, sin(ball->angle), cos(ball->angle), 0.0f);
        for (j = 0; j < M615_BALL_MAX; j++) {
            if (i != j) {
                M615_BALL *ball2 = fn_1_9518(j);
                M615_SPHERE sphere2;
                HuVecF diff;
                HuVecF normal;
                float dist;

                sphere2.pos = ball2->pos;
                sphere2.radius = 100.0f;
                fn_1_644(&diff, &sphere.pos, &sphere2.pos);
                dist = fn_1_67C(&normal, &diff);
                if (dist < sphere.radius + sphere2.radius) {
                    float push = (sphere.radius + sphere2.radius) - dist;
                    HuVecF dir2;
                    HuVecF vec;
                    float dot;

                    fn_1_444(&dir2, sin(ball2->angle), cos(ball2->angle), 0.0f);
                    fn_1_85C(&vec, &normal, push);
                    fn_1_60C(&ball->push, &ball->push, &vec);
                    fn_1_85C(&ball->push, &ball->push, 0.5f);
                    dot = fabsf(2.0f * fn_1_5A4(&dir, &normal));
                    ball->dir.x += dir.x + normal.x * dot;
                    ball->dir.y += dir.y + normal.y * dot;
                    ball->dir.z += dir.z + normal.z * dot;
                    fn_1_60C(&ball->dir, &ball->dir, &dir2);
                    fn_1_67C(&ball->dir, &ball->dir);
                    ball->scale = 0.8f;
                }
            }
        }
    }
}

void fn_1_AF3C(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particleP->data;
    s32 i;

    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time++;
            data->color.r = 255;
            data->color.g = 0;
            data->color.b = 255;
            data->color.a = 192;
        }
    }
}

void fn_1_AFB0(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particleP->data;
    s32 i;
    s32 alpha;

    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time++;
            data->color.r = 64;
            data->color.g = 64;
            data->color.b = 64;
            data->color.a = 64;
            data->scale = 240.00002f;
        }
        if (data->time == 1) {
            alpha = data->color.a - 2;
            if (alpha <= 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = alpha;
            data->color.r = alpha;
            data->color.g = alpha;
            data->color.b = alpha;
        }
    }
}

void fn_1_B094(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particleP->data;
    s32 i;

    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            float angle = 2.0f * frandf();
            float power = frandf();
            s32 colorNo = rand8() % 14;

            data->time++;
            data->parManId = rand8() % 32;
            data->vel.x = 8.0 * (power * sin(M_PI * angle));
            data->vel.y = 8.0 * (power * cos(M_PI * angle));
            data->vel.z = 0.0f;
            data->pos.x += 100.0 * (power * sin(M_PI * angle));
            data->pos.y += 100.0 * (power * cos(M_PI * angle));
            data->color.r = lbl_1_rodata_B8[colorNo].r;
            data->color.g = lbl_1_rodata_B8[colorNo].g;
            data->color.b = lbl_1_rodata_B8[colorNo].b;
            data->color.a = 128;
            data->scale = 64.0 + rand8() % 64;
        }
        if (data->time == 1) {
            s32 alpha = data->color.a - 1;

            data->pos.y += data->vel.y;
            data->vel.y -= 0.1f;
            data->parManId++;
            if (data->pos.y < 0.5f * data->scale) {
                data->pos.y = 0.5f * data->scale;
                data->vel.y = 0.5f * -data->vel.y;
            } else if (data->pos.y > 0.0f) {
                data->pos.x += data->vel.x;
            }
            if (data->pos.y > 1200.0f) {
                data->pos.y = 1200.0f;
            }
            if (data->pos.x < -850.0f + 0.5f * data->scale) {
                data->pos.x = -850.0f + 0.5f * data->scale;
                data->vel.x = -data->vel.x;
            } else if (data->pos.x > 850.0f - 0.5f * data->scale) {
                data->pos.x = 850.0f - 0.5f * data->scale;
                data->vel.x = -data->vel.x;
            }
            if (alpha <= 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = alpha;
        }
    }
}

void fn_1_B4F8(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particleP->data;
    s32 i;
    s32 alpha;
    float speed;

    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time++;
            data->color.a = 255;
            data->scale = 160.0f;
            data->pos.z = 150.0f;
        }
        if (data->time == 1) {
            alpha = data->color.a;
            fn_1_60C(&data->pos, &data->pos, &data->vel);
            speed = fn_1_67C(&data->vel, &data->vel);
            speed += -speed / 10.0f;
            fn_1_85C(&data->vel, &data->vel, speed);
            if (data->pos.x < -800.0f) {
                data->pos.x = -800.0f;
                data->vel.x = -data->vel.x;
            } else if (data->pos.x > 800.0f) {
                data->pos.x = 800.0f;
                data->vel.x = -data->vel.x;
            }
            if (data->pos.y < 50.0f) {
                data->pos.y = 50.0f;
                data->vel.y = -data->vel.y;
            } else if (data->pos.y > 1150.0f) {
                data->pos.y = 1150.0f;
                data->vel.y = -data->vel.y;
            }
            if (speed < 0.1f) {
                alpha -= 16;
            }
            if (alpha <= 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = alpha;
        }
    }
}

void fn_1_B71C(OMOBJ *obj)
{
    M615_BALL *work = obj->data;

    work->obj = omAddObjEx(lbl_1_bss_4, 40, 2, 0, OM_GRP_NONE, NULL);
    work->obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_m615, 0x05));
    omSetStatBit(work->obj, OM_STAT_MODELPAUSE);
    Hu3DModelLayerSet(work->obj->mdlId[0], 5);
    work->obj->mdlId[1] = Hu3DModelDieCreate(HuDataSelHeapReadNum(DATANUM(DATA_m615, 0x08), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(work->obj->mdlId[1], 5);
    Hu3DModelAttrSet(work->obj->mdlId[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->obj->mdlId[1], HU3D_MOTATTR_PAUSE);
    Hu3DModelShadowSet(work->obj->mdlId[0]);
    work->pos = lbl_1_rodata_F0[work->no % M615_BALL_MAX];
    work->pos.x = 1500.0f * frandf() - 750.0f;
    Hu3DModelPosSetV(work->obj->mdlId[0], &work->pos);
    work->angle = M_PI / 2 + M_PI * (rand8() % 2);
    work->speed = 12.0f;
    work->scale = 1.0f;
    work->scaleX = 1.0f;
    work->scaleY = 1.0f;
    {
        HU3D_PARTICLE_DATA *data;
        HU3D_MODELID mdlId;
        HU3D_PARTICLE *particle;
        s32 i;

        work->glowMdlId = Hu3DParticleCreate(HuSprAnimRead(HuDataReadNum(DATANUM(DATA_m615, 0x0C), HU_MEMNUM_OVL)), 1);
        mdlId = work->glowMdlId;
        particle = Hu3DData[mdlId].hookData;
        Hu3DParticleBlendModeSet(mdlId, HU3D_PARTICLE_BLEND_NORMAL);
        Hu3DParticleHookSet(mdlId, fn_1_AF3C);
        Hu3DModelLayerSet(mdlId, 6);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        data = particle->data;
        for (i = 0; i < particle->maxCnt; i++, data++) {
            data->time = -1;
            data->scale = 0.0f;
        }
    }
    {
        HU3D_PARTICLE *particle;
        s32 i;
        HU3D_MODELID mdlId;

        work->trailMdlId = Hu3DParticleCreate(HuSprAnimRead(HuDataReadNum(DATANUM(DATA_m615, 0x0A), HU_MEMNUM_OVL)), 64);
        mdlId = work->trailMdlId;
        particle = Hu3DData[mdlId].hookData;
        Hu3DParticleBlendModeSet(mdlId, HU3D_PARTICLE_BLEND_ADDCOL);
        Hu3DParticleHookSet(mdlId, fn_1_AFB0);
        Hu3DModelLayerSet(mdlId, 6);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        for (i = 0; i < particle->maxCnt; i++) {
            memset(&particle->data[i], 0, sizeof(HU3D_PARTICLE_DATA));
            particle->data[i].time = -1;
            particle->data[i].cameraBit = 1;
        }
    }
    {
        HU3D_PARTICLE *particle;
        s32 i;
        HU3D_MODELID mdlId;

        work->breakMdlId = Hu3DParticleCreate(HuSprAnimRead(HuDataReadNum(DATANUM(DATA_m615, 0x0B), HU_MEMNUM_OVL)), 255);
        mdlId = work->breakMdlId;
        particle = Hu3DData[mdlId].hookData;
        Hu3DParticleBlendModeSet(mdlId, HU3D_PARTICLE_BLEND_ADDCOL);
        Hu3DParticleHookSet(mdlId, fn_1_B094);
        Hu3DModelLayerSet(mdlId, 6);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        for (i = 0; i < particle->maxCnt; i++) {
            memset(&particle->data[i], 0, sizeof(HU3D_PARTICLE_DATA));
            particle->data[i].time = -1;
            particle->data[i].cameraBit = 1;
        }
    }
    {
        HU3D_PARTICLE *particle;
        s32 i;
        HU3D_MODELID mdlId;

        work->hitMdlId = Hu3DParticleCreate(HuSprAnimRead(HuDataReadNum(DATANUM(DATA_m615, 0x0B), HU_MEMNUM_OVL)), 64);
        mdlId = work->hitMdlId;
        particle = Hu3DData[mdlId].hookData;
        Hu3DParticleBlendModeSet(mdlId, HU3D_PARTICLE_BLEND_NORMAL);
        Hu3DParticleHookSet(mdlId, fn_1_B4F8);
        Hu3DModelLayerSet(mdlId, 6);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        for (i = 0; i < particle->maxCnt; i++) {
            memset(&particle->data[i], 0, sizeof(HU3D_PARTICLE_DATA));
            particle->data[i].time = -1;
            particle->data[i].cameraBit = 1;
        }
    }
    fn_1_390(obj, fn_1_BCE8);
}

void fn_1_BCE8(OMOBJ *obj)
{
    M615_BALL *work = obj->data;
    M615_CAPSULE capsule;
    M615_CAPSULE playerCapsule;
    M615_CAPSULE wallCapsule;
    HuVecF dir;
    HuVecF oldDir;
    HuVecF newDir;
    s32 j;
    M615_HIT *hit;
    float scaleX;
    float scaleY;
    s32 i;

    work->scale += (1.0f - work->scale) / 8.0f;
    work->scaleX += (1.0f - work->scaleX) / 5.0f;
    work->scaleY += (1.0f - work->scaleY) / 5.0f;
    if (0.0f == fn_1_574(&work->dir)) {
        dir.x = sin(work->angle);
        dir.y = cos(work->angle);
        dir.z = 0.0f;
    } else {
        dir = work->dir;
    }
    fn_1_85C(&dir, &dir, work->speed);
    oldDir = dir;
    newDir = dir;
    fn_1_60C(&dir, &dir, &work->push);
    capsule.seg.origin = work->pos;
    capsule.seg.dir = dir;
    capsule.radius = 100.0f;
    for (i = 0; i < 4; i++) {
        M615_PLAYER *player = fn_1_9500(i);

        if (player->activeF != 0) {
            HuVecF move;

            fn_1_644(&move, &player->pos, &player->oldPos);
            playerCapsule.seg.origin = player->oldPos;
            playerCapsule.seg.dir = move;
            playerCapsule.radius = 100.0f;
            if (fn_1_181C(&capsule.seg, &playerCapsule.seg, NULL, NULL)
                <= capsule.radius * capsule.radius + playerCapsule.radius * playerCapsule.radius) {
                HuVecF pos;
                HuVecF normal;
                HuVecF hitDir;
                HuVecF push;
                HuVecF vel;
                HuVecF moveDir;
                float dist;

                fn_1_60C(&dir, &dir, &move);
                fn_1_67C(&dir, &dir);
                fn_1_85C(&dir, &dir, work->speed);
                fn_1_60C(&pos, &work->pos, &dir);
                fn_1_644(&normal, &pos, &player->pos);
                dist = fn_1_67C(&normal, &normal);
                if (dist <= capsule.radius + playerCapsule.radius) {
                    push = normal;
                    fn_1_85C(&push, &push, (capsule.radius + playerCapsule.radius) - dist);
                    fn_1_60C(&dir, &dir, &push);
                }
                fn_1_67C(&moveDir, &oldDir);
                fn_1_67C(&hitDir, &normal);
                fn_1_85C(&hitDir, &hitDir, -1.0f);
                fn_1_60C(&vel, &hitDir, &moveDir);
                fn_1_85C(&vel, &vel, 2.0f * work->speed);
                player->player->actor->velWorld = vel;
                {
                    HuVecF up = { 0.0f, 1.0f, 0.0f };

                    if (fn_1_5A4(&hitDir, &up) < 1.0f && player->hitOnF[work->no] != 0) {
                        HU3D_MODELID mdlId;
                        HU3D_PARTICLE *particle;
                        HU3D_PARTICLE_DATA *data;

                        lbl_1_bss_1C[i]++;
                        if (lbl_1_bss_1C[i] > 99) {
                            lbl_1_bss_1C[i] = 99;
                        }
                        work->scale = 1.35f;
                        work->scaleX = work->scaleY = 1.0f;
                        mdlId = work->hitMdlId;
                        particle = Hu3DData[mdlId].hookData;
                        data = particle->data;
                        for (j = 0; j < particle->maxCnt; j++, data++) {
                            if (data->time < 0) {
                                GXColor color = lbl_1_rodata_B8[player->charNo];

                                data->time = 0;
                                data->color.r = color.r;
                                data->color.g = color.g;
                                data->color.b = color.b;
                                data->vel = normal;
                                fn_1_85C(&data->vel, &data->vel, 50.0f);
                                data->pos = work->pos;
                                break;
                            }
                        }
                        omVibrate(i, 12, 7, 3);
                        {
                            s32 seId[4] = { 1735, 1736, 1737, 1738 };
                            HuVecF pos2D;
                            float pan;

                            Hu3D3Dto2D(&player->pos, 1, &pos2D);
                            pan = 64.0f * (pos2D.x / 576.0f);
                            pan = (pan < 0.0f) ? 0.0f : ((pan > 64.0f) ? 64.0f : pan);
                            pan += 32.0f;
                            HuAudFXPlayPan(seId[i], pan);
                        }
                        player->hitDist[work->no] = 2.5f * player->hitDist[work->no];
                    }
                }
                player->hitOnF[work->no] = 0;
                oldDir = dir;
                newDir = dir;
            }
        }
    }
    wallCapsule.seg.origin = work->pos;
    wallCapsule.seg.dir = dir;
    wallCapsule.radius = 100.0f;
    hit = fn_1_9238(lbl_1_bss_48, &wallCapsule);
    if (hit) {
        HuVecF moveDir;
        HuVecF normal;
        HuVecF pos2D;
        float dot;
        float pan;

        normal = hit->normal;
        dot = fabsf(2.0f * fn_1_5A4(&oldDir, &normal));
        newDir.x = oldDir.x + normal.x * dot;
        newDir.y = oldDir.y + normal.y * dot;
        newDir.z = oldDir.z + normal.z * dot;
        fn_1_67C(&newDir, &newDir);
        fn_1_85C(&newDir, &newDir, work->speed);
        dir = newDir;
        fn_1_67C(&moveDir, &oldDir);
        if (fabsf(normal.x) > 0.0f) {
            float power = fabsf(fn_1_5A4(&moveDir, &normal));

            work->scaleX = 1.0f - 0.75f * power;
        }
        if (fabsf(normal.y) > 0.0f) {
            float power = fabsf(fn_1_5A4(&moveDir, &normal));

            work->scaleY = 1.0f - 0.75f * power;
        }
        Hu3D3Dto2D(&work->pos, 1, &pos2D);
        pan = 64.0f * (pos2D.x / 576.0f);
        pan = (pan < 0.0f) ? 0.0f : ((pan > 64.0f) ? 64.0f : pan);
        pan += 32.0f;
        HuAudFXPlayPan(1734, pan);
    }
    dir.z = 0.0f;
    work->angle = atan2f(newDir.x, newDir.y);
    work->vel = dir;
    fn_1_60C(&work->pos, &work->pos, &dir);
    Hu3DModelPosSetV(work->obj->mdlId[0], &work->pos);
    scaleX = work->scale * work->scaleX;
    scaleY = work->scale * work->scaleY;
    if (scaleX > 1.25f) {
        scaleX = 1.25f;
    }
    if (scaleX < 0.75f) {
        scaleX = 0.75f;
    }
    if (scaleY > 1.25f) {
        scaleY = 1.25f;
    }
    if (scaleY < 0.75f) {
        scaleY = 0.75f;
    }
    Hu3DModelScaleSet(work->obj->mdlId[0], scaleX, scaleY, 1.0f);
    {
        HU3D_MODELID mdlId = work->trailMdlId;
        HU3D_PARTICLE *particle = Hu3DData[mdlId].hookData;
        HU3D_PARTICLE_DATA *data = particle->data;
        s32 j;

        for (j = 0; j < particle->maxCnt; j++, data++) {
            if (data->time < 0) {
                data->time = 0;
                data->pos = work->pos;
                break;
            }
        }
    }
    if (MgSeqModeGet() == 6) {
        omVibrate(i, 30, 30, 0);
        Hu3DModelPosSetV(work->obj->mdlId[1], &work->pos);
        Hu3DModelAttrReset(work->obj->mdlId[1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(work->obj->mdlId[1], HU3D_MOTATTR_PAUSE);
        if (work->no == 0) {
            HuAudFXPlay(1739);
            HuAudFXPlay(1740);
        }
        fn_1_390(obj, fn_1_C9DC);
        return;
    }
}

void fn_1_C9DC(OMOBJ *obj)
{
    M615_BALL *work = obj->data;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 i;
    HU3D_MODELID mdlId;

    Hu3DModelAttrSet(work->obj->mdlId[0], HU3D_ATTR_DISPOFF);
    mdlId = work->breakMdlId;
    particle = Hu3DData[mdlId].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = work->pos;
        }
    }
    if (MgSeqModeGet() == 7) {
        fn_1_390(obj, fn_1_CAB0);
        return;
    }
}

void fn_1_CAB0(OMOBJ *obj)
{
    M615_BALL *work = obj->data;
}

void fn_1_CAC4(OMOBJ *obj)
{
    M615_CAMERA *work = obj->data;
    HU3D_MOTIONID motId;

    motId = Hu3DMotionCreateData(DATANUM(DATA_m615, 0x09));
    work->mdlId = Hu3DModelCameraCreate(motId, 1);
    fn_1_390(obj, fn_1_CB3C);
}

void fn_1_CB3C(OMOBJ *obj)
{
    M615_CAMERA *work = obj->data;

    if (MgSeqModeGet() == 7) {
        Hu3DCameraPosGet(1, &work->pos, &work->up, &work->target);
        Hu3DCameraMotionOff(work->mdlId);
        if (_CheckFlag(FLAG_INST_DECA)) {
            fn_1_390(obj, NULL);
            return;
        }
        fn_1_390(obj, fn_1_CBD0);
        return;
    }
}

void fn_1_CBD0(OMOBJ *obj)
{
    M615_CAMERA *work = obj->data;
    HuVecF center;
    s32 num = 0;
    s32 i;
    float minX;
    float maxX;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_C[i] == 1) {
            M615_PLAYER *player = fn_1_9500(i);
            HuVecF pos;

            MgActorPosGet(player->player->actor, &pos);
            minX = pos.x;
            maxX = pos.x;
            center = pos;
            num++;
            break;
        }
    }
    for (; i < 4; i++) {
        if (lbl_1_bss_C[i] == 1) {
            M615_PLAYER *player = fn_1_9500(i);
            HuVecF pos;

            MgActorPosGet(player->player->actor, &pos);
            if (minX > pos.x) {
                minX = pos.x;
            }
            if (maxX < pos.x) {
                maxX = pos.x;
            }
            fn_1_60C(&center, &center, &pos);
            num++;
        }
    }
    if (num == 0) {
        lbl_1_bss_8++;
        fn_1_390(obj, NULL);
        return;
    } else {
        HuVecF dir;
        float curDist;
        float width;
        float widen;
        float moveR;
        float moveL;
        float dist;
        float fov;
        float height;

        minX -= 80.0f;
        maxX += 80.0f;
        if (fabs(maxX - minX) < 800.0) {
            widen = 800.0 - fabs(maxX - minX);
            minX -= 0.5f * widen;
            maxX += 0.5f * widen;
        }
        if (minX < -850.0f) {
            moveR = fabs(-850.0f - minX);
            minX += moveR;
            maxX += moveR;
        }
        if (maxX > 850.0f) {
            moveL = fabs(850.0f - maxX);
            minX -= moveL;
            maxX -= moveL;
        }
        center.x = 0.5f * (minX + maxX);
        center.y = 75.0f;
        center.z = 0.0f;
        width = 0.5 * fabs(maxX - minX);
        fov = 0.5235988f;
        height = 0.75f * width;
        dist = height / tanf(0.5f * fov);
        center.y = 0.5f * width;
        work->target.x += (center.x - work->target.x) / 15.0f;
        work->target.y += (center.y - work->target.y) / 15.0f;
        fn_1_644(&dir, &work->target, &work->pos);
        curDist = fn_1_67C(&dir, &dir);
        fn_1_444(&dir, 0.0f, 0.0f, -1.0f);
        curDist += (dist - curDist) / 15.0f;
        work->pos = work->target;
        fn_1_85C(&dir, &dir, -curDist);
        fn_1_60C(&work->pos, &work->pos, &dir);
        Hu3DCameraPosSetV(1, &work->pos, &work->up, &work->target);
        if (absf(dist - curDist) < 10.0f) {
            lbl_1_bss_8++;
            fn_1_390(obj, NULL);
            return;
        }
    }
}

void fn_1_D118(OMOBJ *obj)
{
    M615_SCORE *work = obj->data;

    work->charNo = GwPlayerConf[work->no].charNo;
    work->sprGrpId = MgScoreBoxCreateChar(96, 48, work->charNo);
    MgScoreBoxPosSet(work->sprGrpId, lbl_1_data_B4[work->posNo].x, lbl_1_data_B4[work->posNo].y);
    MgScoreBoxDispSet(work->sprGrpId, FALSE);
    work->score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
    MgScoreUnitBankSet(work->score, 17);
    MgScoreMaxDigitSet(work->score, 2);
    MgScoreDispOff(work->score);
    MgScorePosSet(work->score, 7.0f + lbl_1_data_B4[work->posNo].x, lbl_1_data_B4[work->posNo].y);
    MgScoreColorSet(work->score, 255, 216, 21);
    MgScoreValueSet(work->score, 0);
    fn_1_390(obj, fn_1_D270);
}

void fn_1_D270(OMOBJ *obj)
{
    M615_SCORE *work = obj->data;

    if (MgSeqModeGet() == 5) {
        MgScoreBoxDispSet(work->sprGrpId, TRUE);
        MgScoreDispOn(work->score);
        fn_1_390(obj, fn_1_D2D8);
        return;
    }
}

void fn_1_D2D8(OMOBJ *obj)
{
    M615_SCORE *work = obj->data;

    MgScoreValueSet(work->score, lbl_1_bss_1C[work->no]);
}

void fn_1_D32C(float radius)
{
    HuVecF ofs[4];
    s32 i;
    s32 j;

    memset(ofs, 0, sizeof(ofs));
    for (i = 0; i < 4; i++) {
        M615_PLAYER *player = fn_1_9500(i);
        HuVecF pos;

        MgActorPosGet(player->player->actor, &pos);
        if (pos.x < -750.0f) {
            pos.x = -750.0f;
        }
        if (pos.x > 750.0f) {
            pos.x = 750.0f;
        }
        MgActorPosSetRaw(player->player->actor, &pos);
    }
    for (i = 0; i < 4; i++) {
        M615_PLAYER *player = fn_1_9500(i);
        HuVecF pos;

        MgActorPosGet(player->player->actor, &pos);
        pos.y += radius;
        pos.z = 0.0f;
        for (j = 0; j < 4; j++) {
            if (i != j) {
                M615_PLAYER *player2 = fn_1_9500(j);
                HuVecF diff;
                HuVecF normal;
                HuVecF pos2;
                float dist;

                MgActorPosGet(player2->player->actor, &pos2);
                pos2.y += radius;
                pos2.z = 0.0f;
                fn_1_644(&diff, &pos, &pos2);
                dist = fn_1_67C(&normal, &diff);
                if (0.0f == normal.x) {
                    normal.x = (pos.x >= 0.0f) ? -1 : 1;
                    fn_1_67C(&normal, &normal);
                }
                if (dist <= radius + radius) {
                    float push = 0.5f * ((radius + radius) - dist);
                    HuVecF vec;

                    fn_1_85C(&vec, &normal, push);
                    fn_1_60C(&ofs[i], &ofs[i], &vec);
                    HuPadStkX[player->player->padNo] *= 0.55f;
                    HuPadStkY[player->player->padNo] *= 0.55f;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        M615_PLAYER *player = fn_1_9500(i);
        HuVecF pos;

        MgActorPosGet(player->player->actor, &pos);
        fn_1_60C(&pos, &pos, &ofs[i]);
        MgActorPosSetRaw(player->player->actor, &pos);
    }
}

void fn_1_D708(OMOBJ *obj)
{
    M615_PLAYERMAN *work = obj->data;

    fn_1_390(obj, fn_1_D748);
}

void fn_1_D748(OMOBJ *obj)
{
    M615_PLAYERMAN *work = obj->data;

    fn_1_D32C(60.0f);
    if (MgSeqModeGet() == 6) {
        fn_1_390(obj, fn_1_D7A8);
        return;
    }
}

void fn_1_D7A8(OMOBJ *obj)
{
    M615_PLAYERMAN *work = obj->data;

    fn_1_D32C(100.0f);
}

void fn_1_D7E8(M615_PLAYER *work, s32 motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[motNo], 0.0f, shift, attr);
    }
}

void fn_1_D864(M615_PLAYER *work)
{
    HuVecF pos;
    float speed;
    s32 i;

    MgActorPosGet(work->player->actor, &pos);
    pos.z = 0.0f;
    MgActorPosSetRaw(work->player->actor, &pos);
    work->oldPos = work->pos;
    work->pos = pos;
    work->pos.y += 100.0f;
    speed = fn_1_67C(&work->player->actor->velWorld, &work->player->actor->velWorld);
    speed += -speed / 6.0f;
    fn_1_85C(&work->player->actor->velWorld, &work->player->actor->velWorld, speed);
    for (i = 0; i < M615_BALL_MAX; i++) {
        work->hitDist[i] += (1.0f - work->hitDist[i]) / 15.0f;
    }
    for (i = 0; i < M615_BALL_MAX; i++) {
        if (work->hitOnF[i] == 0) {
            M615_BALL *ball = fn_1_9518(i);
            HuVecF diff;

            fn_1_644(&diff, &ball->pos, &work->pos);
            if (fn_1_454(&diff) > 100.0f * work->hitDist[i]) {
                work->hitOnF[i] = 1;
            }
        }
    }
    if (MgPlayerVibAttrCheck(work->player, MGPLAYER_VIBATTR_SQUISH)) {
        omVibrate(work->no, 20, 7, 3);
    }
}

void fn_1_DA90(OMOBJ *obj)
{
    M615_PLAYER *work = obj->data;
    s32 i;

    work->charNo = GwPlayerConf[work->no].charNo;
    {
        MGACTOR_PARAM param = { 0 };
        HuVecF pos;

        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = work->no;
        param.type = 0;
        param.attr = 0;
        param.correctHookParam = 0;
        param.narrowHook = NULL;
        param.correctHook = NULL;
        work->player = MgPlayerCreate(work->no, &param, 2, 1, MGPLAYER_ACTFLAG_WALK | MGPLAYER_ACTFLAG_JUMP | MGPLAYER_ACTFLAG_STUN, lbl_1_data_40);
        MgPlayerComStkOn(work->player);
        MgActorColAttrSet(work->player->actor, 0x80);
        Hu3DModelShadowSet(work->player->actor->mdlId);
        Hu3DModelLayerSet(work->player->actor->mdlId, 5);
        pos = lbl_1_data_84[work->posNo];
        MgActorPosSet(work->player->actor, &pos);
        work->pos = pos;
    }
    work->oldPos = work->pos;
    work->oldPos.y += 100.0f;
    work->pos.y += 100.0f;
    for (i = 0; i < M615_BALL_MAX; i++) {
        work->hitOnF[i] = 0;
        work->hitDist[i] = 1.0f;
    }
    work->activeF = 1;
    work->motNo = -1;
    work->comPosX = 1700.0f * frandf() - 850.0f;
    fn_1_390(obj, fn_1_DD08);
}

void fn_1_DD08(OMOBJ *obj)
{
    M615_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 5) {
        if (GwPlayerConf[work->no].type != 0) {
            MgPlayerComStkOff(work->player);
            fn_1_390(obj, fn_1_E02C);
            return;
        }
        MgPlayerComStkOff(work->player);
        fn_1_390(obj, fn_1_DDA0);
        return;
    }
}

void fn_1_DDA0(OMOBJ *obj)
{
    M615_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        MgActorColAttrSet(work->player->actor, 4);
        fn_1_390(obj, fn_1_E6BC);
        return;
    }
    fn_1_D864(work);
    if (MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR)) {
        fn_1_390(obj, fn_1_E358);
        return;
    }
}

void fn_1_E02C(OMOBJ *obj)
{
    M615_PLAYER *work = obj->data;
    s32 stkX;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        MgActorColAttrSet(work->player->actor, 4);
        fn_1_390(obj, fn_1_E6BC);
        return;
    }
    fn_1_D864(work);
    if (MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR)) {
        MgPlayerPadSet(work->player, 0, 0, PAD_BUTTON_A, PAD_BUTTON_A);
        fn_1_390(obj, fn_1_E358);
        return;
    }
    if (lbl_1_rodata_114[GwPlayerConf[work->no].comDif](work, &stkX)) {
        MgPlayerPadSet(work->player, stkX, 0, PAD_BUTTON_A, PAD_BUTTON_A);
        fn_1_390(obj, fn_1_E358);
        return;
    }
    MgPlayerPadSet(work->player, stkX, 0, 0, 0);
}

void fn_1_E358(OMOBJ *obj)
{
    M615_PLAYER *work = obj->data;
    s32 stkX;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        MgActorColAttrSet(work->player->actor, 4);
        fn_1_390(obj, fn_1_E6BC);
        return;
    }
    fn_1_D864(work);
    if (!work->hitOnF) {
        MgPlayerVibAttrCheck(work->player, MGPLAYER_VIBATTR_HEADJUMP);
    }
    if (!MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR)) {
        if (GwPlayerConf[work->no].type != 0) {
            fn_1_390(obj, fn_1_E02C);
            return;
        }
        fn_1_390(obj, fn_1_DDA0);
        return;
    }
    if (GwPlayerConf[work->no].type != 0 && !MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_SQUISH)) {
        lbl_1_rodata_114[GwPlayerConf[work->no].comDif](work, &stkX);
        MgPlayerPadSet(work->player, stkX, 0, 0, PAD_BUTTON_A);
    }
}

void fn_1_E6BC(OMOBJ *obj)
{
    M615_PLAYER *work = obj->data;
    HuVecF pos;

    MgActorPosGet(work->player->actor, &pos);
    pos.z = 0.0f;
    MgActorPosSetRaw(work->player->actor, &pos);
    work->activeF = 0;
    fn_1_444(&work->player->actor->vel, 0.0f, 0.0f, 0.0f);
    fn_1_444(&work->player->actor->velWorld, 0.0f, 0.0f, 0.0f);
    if (_CheckFlag(FLAG_INST_DECA)) {
        work->player->actor->rotY = fmodf(work->player->actor->rotY, 180.0f);
        fn_1_390(obj, fn_1_E8EC);
        return;
    }
    if (MgSeqModeGet() == 7) {
        fn_1_D7E8(work, 1, 4.0f, HU3D_MOTATTR_LOOP);
        work->player->actor->rotY = fmodf(work->player->actor->rotY, 180.0f);
        fn_1_390(obj, fn_1_EC50);
        return;
    }
}

void fn_1_E8EC(OMOBJ *obj)
{
    M615_PLAYER *work = obj->data;
    float target = 0.0f;
    float rot = M_PI * work->player->actor->rotY / 180.0;
    HuVecF targetDir;
    HuVecF dir;
    float cross;
    float angle;
    float newRot;

    fn_1_444(&targetDir, sin(target), 0.0f, cos(target));
    fn_1_444(&dir, sin(rot), 0.0f, cos(rot));
    angle = fn_1_398(fn_1_5A4(&targetDir, &dir));
    cross = targetDir.x * dir.z - targetDir.z * dir.x;
    newRot = rot;
    if (cross >= 0.0f) {
        newRot += 0.1f * angle;
    } else if (cross < 0.0f) {
        newRot -= 0.1f * angle;
    }
    while (newRot > 2.0 * M_PI) {
        newRot -= 2.0 * M_PI;
    }
    while (newRot < -2.0 * M_PI) {
        newRot += 2.0 * M_PI;
    }
    work->player->actor->rotY = 180.0f * newRot / M_PI;
    fn_1_444(&work->player->actor->vel, 0.0f, 0.0f, 0.0f);
    fn_1_444(&work->player->actor->velWorld, 0.0f, 0.0f, 0.0f);
    if (absf(newRot - rot) <= 0.01f) {
        work->player->actor->rotY = 0.0f;
        fn_1_D7E8(work, 0, 4.0f, HU3D_MOTATTR_LOOP);
        fn_1_390(obj, NULL);
        return;
    }
}

void fn_1_EC50(OMOBJ *obj)
{
    M615_PLAYER *work = obj->data;
    float target = 0.0f;
    float rot = M_PI * work->player->actor->rotY / 180.0;
    HuVecF targetDir;
    HuVecF dir;
    float cross;
    float angle;
    float newRot;

    fn_1_444(&targetDir, sin(target), 0.0f, cos(target));
    fn_1_444(&dir, sin(rot), 0.0f, cos(rot));
    angle = fn_1_398(fn_1_5A4(&targetDir, &dir));
    cross = targetDir.x * dir.z - targetDir.z * dir.x;
    newRot = rot;
    if (cross >= 0.0f) {
        newRot += 0.1f * angle;
    } else if (cross < 0.0f) {
        newRot -= 0.1f * angle;
    }
    while (newRot > 2.0 * M_PI) {
        newRot -= 2.0 * M_PI;
    }
    while (newRot < -2.0 * M_PI) {
        newRot += 2.0 * M_PI;
    }
    work->player->actor->rotY = 180.0f * newRot / M_PI;
    fn_1_444(&work->player->actor->vel, 0.0f, 0.0f, 0.0f);
    fn_1_444(&work->player->actor->velWorld, 0.0f, 0.0f, 0.0f);
    if (absf(newRot - rot) <= 0.01f) {
        work->player->actor->rotY = 0.0f;
        lbl_1_bss_8++;
        fn_1_D7E8(work, 0, 4.0f, HU3D_MOTATTR_LOOP);
        fn_1_390(obj, fn_1_EFD4);
        return;
    }
}

void fn_1_EFD4(OMOBJ *obj)
{
    M615_PLAYER *work = obj->data;
    HuVecF pos;

    MgActorPosGet(work->player->actor, &pos);
    pos.z = 0.0f;
    MgActorPosSetRaw(work->player->actor, &pos);
    if (MgSeqModeGet() == 8) {
        fn_1_390(obj, fn_1_F058);
        return;
    }
}

void fn_1_F058(OMOBJ *obj)
{
    M615_PLAYER *work = obj->data;
    HuVecF pos;

    MgActorPosGet(work->player->actor, &pos);
    pos.z = 0.0f;
    MgActorPosSetRaw(work->player->actor, &pos);
    if (lbl_1_bss_C[work->no] == 1) {
        fn_1_D7E8(work, 14, 4.0f, 0);
    } else {
        fn_1_D7E8(work, 15, 4.0f, 0);
    }
}

s32 fn_1_F170(M615_PLAYER *work, s32 *stkX)
{
    *stkX = 0;
    if (MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_SQUISH)) {
        return FALSE;
    }
    if (fabsf(work->pos.x - work->comPosX) <= 80.0f) {
        work->comPosX = 1500.0f * frandf() - 750.0f;
    }
    if (work->pos.x < work->comPosX) {
        *stkX = 56;
    } else if (work->pos.x > work->comPosX) {
        *stkX = -56;
    }
    if (rand8() % 180 == 0) {
        return TRUE;
    }
    return FALSE;
}

s32 fn_1_F2D4(M615_PLAYER *work, s32 *stkX)
{
    HuVecF pos;
    s32 i;

    *stkX = 0;
    MgActorPosGet(work->player->actor, &pos);
    if (MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_SQUISH)) {
        return FALSE;
    }
    if (fabsf(work->pos.x - work->comPosX) <= 80.0f) {
        work->comPosX = 1500.0f * frandf() - 750.0f;
    }
    if (work->pos.x < work->comPosX) {
        *stkX = 56;
    } else if (work->pos.x > work->comPosX) {
        *stkX = -56;
    }
    if (!MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_SQUISH)) {
        for (i = 0; i < 4; i++) {
            if (i != work->no) {
                M615_PLAYER *player = fn_1_9500(i);
                M615_SEG seg;
                HuVecF pos2;

                MgActorPosGet(player->player->actor, &pos2);
                seg.origin = pos;
                if (*stkX > 0) {
                    fn_1_444(&seg.dir, 100.0f, 0.0f, 0.0f);
                } else {
                    fn_1_444(&seg.dir, -100.0f, 0.0f, 0.0f);
                }
                if (fn_1_643C(&pos2, &seg) <= 1600.0f) {
                    return TRUE;
                }
            }
        }
    }
    if (rand8() % 120 == 0) {
        return TRUE;
    }
    return FALSE;
}

s32 fn_1_F554(M615_PLAYER *work, s32 *stkX)
{
    HuVecF pos;
    HuVecF down = { 0.0f, -1.0f, 0.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF diff;
    HuVecF ballPos;
    s32 i;
    M615_BALL *ball;
    s32 ballNo;
    float minDist;
    float power;

    *stkX = 0;
    MgActorPosGet(work->player->actor, &pos);
    ballNo = 0;
    ball = fn_1_9518(ballNo);
    ballPos = ball->pos;
    fn_1_644(&diff, &ballPos, &pos);
    minDist = fn_1_454(&diff);
    for (i = 1; i < M615_BALL_MAX; i++) {
        ball = fn_1_9518(i);
        ballPos = ball->pos;
        fn_1_644(&diff, &ballPos, &pos);
        if (fn_1_454(&diff) < minDist) {
            ballNo = i;
            minDist = fn_1_454(&diff);
        }
    }
    ballPos = fn_1_9518(ballNo)->pos;
    power = fabsf(ballPos.x - pos.x);
    if (power > 10.0f) {
        power = 10.0f;
    }
    *stkX = (pos.x > ballPos.x) ? -5.6f : 5.6f;
    *stkX *= power;
    if (minDist <= 450.0f && minDist > 80.0f) {
        return TRUE;
    }
    if (!MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_SQUISH)) {
        for (i = 0; i < 4; i++) {
            if (i != work->no) {
                M615_PLAYER *player = fn_1_9500(i);
                M615_SEG seg;
                HuVecF pos2;

                MgActorPosGet(player->player->actor, &pos2);
                seg.origin = pos;
                if (*stkX > 0) {
                    fn_1_444(&seg.dir, 100.0f, 0.0f, 0.0f);
                } else {
                    fn_1_444(&seg.dir, -100.0f, 0.0f, 0.0f);
                }
                if (fn_1_643C(&pos2, &seg) <= 1600.0f) {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

s32 fn_1_F938(M615_PLAYER *work, s32 *stkX)
{
    HuVecF pos;
    HuVecF down = { 0.0f, -1.0f, 0.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    u32 time = (u32)MgSeqTimerValueGet() / 60;
    s32 topF = 1;
    s32 i;
    s32 maxScore;
    float ofs;

    *stkX = 0;
    MgActorPosGet(work->player->actor, &pos);
    ofs = pos.x / 850.0f;
    ofs *= -100.0f;
    for (i = 0; i < 4; i++) {
        if (work->no != i && lbl_1_bss_1C[i] >= lbl_1_bss_1C[work->no]) {
            topF = 0;
            break;
        }
    }
    if (topF != 0) {
        maxScore = -1;
        for (i = 0; i < 4; i++) {
            if (work->no != i && maxScore < lbl_1_bss_1C[i]) {
                maxScore = lbl_1_bss_1C[i];
            }
        }
    }
    if (topF != 0 && time <= 10) {
        M615_PLAYER *target = NULL;
        s32 targetNo;
        float maxDot;
        float dist;

        for (i = 0; i < 4; i++) {
            if (i != work->no && maxScore == lbl_1_bss_1C[i]) {
                M615_PLAYER *player = fn_1_9500(i);
                HuVecF playerPos;
                HuVecF diff;
                float dot;

                MgActorPosGet(player->player->actor, &playerPos);
                fn_1_644(&diff, &playerPos, &pos);
                dist = fn_1_67C(&diff, &diff);
                dot = fn_1_5A4(&down, &diff);
                if (dot >= 0.5f && dist <= 500.0f) {
                    target = player;
                    targetNo = i;
                    maxDot = dot;
                    break;
                }
            }
        }
        for (; i < 4; i++) {
            if (i != work->no && maxScore == lbl_1_bss_1C[i]) {
                M615_PLAYER *player = fn_1_9500(i);
                HuVecF playerPos;
                HuVecF diff;
                float dot;

                MgActorPosGet(player->player->actor, &playerPos);
                fn_1_644(&diff, &playerPos, &pos);
                dist = fn_1_67C(&diff, &diff);
                dot = fn_1_5A4(&down, &diff);
                if (dot >= 0.5f && maxDot < dot && dist <= 500.0f) {
                    target = player;
                    targetNo = i;
                    maxDot = dot;
                }
            }
        }
        if (target) {
            HuVecF targetPos;
            float power;

            MgActorPosGet(target->player->actor, &targetPos);
            power = fabsf(targetPos.x - pos.x);
            if (power > 10.0f) {
                power = 10.0f;
            }
            *stkX = (pos.x > targetPos.x) ? -5.6f : 5.6f;
            *stkX *= power;
            return TRUE;
        }
    }
    {
        HuVecF ballPos;
        HuVecF ballDir;
        HuVecF diff;
        s32 ballNo = 0;
        M615_BALL *ball = fn_1_9518(0);
        float minDist;
        float dist;

        ballPos = ball->pos;
        fn_1_644(&diff, &ballPos, &pos);
        minDist = fn_1_454(&diff);
        for (i = 1; i < M615_BALL_MAX; i++) {
            ball = fn_1_9518(i);
            ballPos = ball->pos;
            ballPos.x += ofs;
            ballPos.y += absf(ofs);
            fn_1_644(&diff, &ballPos, &pos);
            if (fn_1_454(&diff) < minDist) {
                ballNo = i;
                minDist = fn_1_454(&diff);
            }
        }
        ball = fn_1_9518(ballNo);
        fn_1_444(&ballDir, sin(ball->angle), cos(ball->angle), 0.0f);
        ballPos = ball->pos;
        ballPos.x += ofs;
        ballPos.y += absf(ofs);
        fn_1_67C(&ballDir, &ballDir);
        fn_1_644(&diff, &ballPos, &pos);
        dist = fn_1_67C(&diff, &diff);
        if (minDist <= 300.0f) {
            float power = fabsf(ballPos.x - pos.x);

            if (power > 10.0f) {
                power = 10.0f;
            }
            *stkX = (pos.x > ballPos.x) ? -5.6f : 5.6f;
            *stkX *= power;
            return TRUE;
        }
        if (fn_1_5A4(&down, &ballDir) >= 0.0f && fn_1_5A4(&up, &diff) >= 0.25f && dist < 600.0f) {
            float power = fabsf(ballPos.x - pos.x);

            if (power > 10.0f) {
                power = 10.0f;
            }
            *stkX = (pos.x > ballPos.x) ? -5.6f : 5.6f;
            *stkX *= power;
            return TRUE;
        }
    }
    if (!MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR) && !MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_SQUISH)) {
        for (i = 0; i < 4; i++) {
            if (i != work->no) {
                M615_PLAYER *player = fn_1_9500(i);
                HuVecF playerPos;
                HuVecF diff;
                HuVecF move;
                float dot;
                float dist;

                MgActorPosGet(player->player->actor, &playerPos);
                fn_1_644(&move, &player->pos, &player->oldPos);
                if (move.y >= 0.0f) {
                    continue;
                }
                fn_1_644(&diff, &playerPos, &pos);
                dist = fn_1_67C(&diff, &diff);
                dot = fn_1_5A4(&up, &diff);
                if (dot >= 0.6f && dist <= 400.0f) {
                    *stkX = (pos.x > playerPos.x) ? 5.6f : -5.6f;
                    *stkX *= 10;
                    if (dot >= 0.75f && dist <= 100.0f) {
                        return TRUE;
                    }
                    return FALSE;
                }
            }
        }
    }
    {
        HuVecF ballPos;
        HuVecF ballDir;
        HuVecF diff;
        s32 ballNo = 0;
        M615_BALL *ball = fn_1_9518(0);
        float minDist;
        float power;

        ballPos = ball->pos;
        ballPos.x += ofs;
        ballPos.y += absf(ofs);
        fn_1_444(&ballDir, sin(ball->angle), cos(ball->angle), 0.0f);
        fn_1_85C(&ballDir, &ballDir, 120.0f * ball->speed);
        fn_1_60C(&ballPos, &ballPos, &ballDir);
        fn_1_644(&diff, &ballPos, &pos);
        minDist = fn_1_454(&diff);
        for (i = 1; i < M615_BALL_MAX; i++) {
            ball = fn_1_9518(i);
            ballPos = ball->pos;
            ballPos.x += ofs;
            ballPos.y += absf(ofs);
            fn_1_444(&ballDir, sin(ball->angle), cos(ball->angle), 0.0f);
            fn_1_85C(&ballDir, &ballDir, 60.0f * ball->speed);
            fn_1_60C(&ballPos, &ballPos, &ballDir);
            fn_1_644(&diff, &ballPos, &pos);
            if (fn_1_454(&diff) < minDist) {
                ballNo = i;
                minDist = fn_1_454(&diff);
            }
        }
        ballPos = fn_1_9518(ballNo)->pos;
        ballPos.x += ofs;
        ballPos.y += absf(ofs);
        power = fabsf(ballPos.x - pos.x);
        if (power > 10.0f) {
            power = 10.0f;
        }
        *stkX = (pos.x > ballPos.x) ? -5.6f : 5.6f;
        *stkX *= power;
    }
    if (!MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_SQUISH)) {
        for (i = 0; i < 4; i++) {
            if (i != work->no) {
                M615_PLAYER *player = fn_1_9500(i);
                M615_SEG seg;
                HuVecF pos2;

                MgActorPosGet(player->player->actor, &pos2);
                seg.origin = pos;
                if (*stkX > 0) {
                    fn_1_444(&seg.dir, 100.0f, 0.0f, 0.0f);
                } else {
                    fn_1_444(&seg.dir, -100.0f, 0.0f, 0.0f);
                }
                if (fn_1_643C(&pos2, &seg) <= 3600.0f) {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}
