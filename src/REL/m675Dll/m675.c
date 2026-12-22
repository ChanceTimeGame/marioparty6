/* @@HEAD@@ */
#define _MATH_H
#include "REL/m675Dll/m675.h"
#include "string.h"

#include "datadir_enum.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double tan(double x);
double atan2(double y, double x);
double fmod(double x, double y);

#pragma cplusplus on
extern inline float sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
#pragma cplusplus reset

extern inline double fabs(double x)
{
    return __fabs(x);
}

static inline float fmodf(float x, float m)
{
    return (float)fmod((double)x, (double)m);
}

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJMAN *lbl_1_bss_40;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_38;
s32 lbl_1_bss_34;
s32 lbl_1_bss_30;
s32 lbl_1_bss_2C;
s32 lbl_1_bss_28;
s32 lbl_1_bss_24;
s16 lbl_1_bss_1C[4];
s16 lbl_1_bss_14[4];
s16 lbl_1_bss_C[4];
s16 lbl_1_bss_4[4];
s32 lbl_1_bss_0;

OM_CAMERA_VIEW lbl_1_data_0 = { { 0.0f, 500.0f, 0.0f }, { -5.0f, 0.0f, 0.0f }, 2000.0f };
HuVecF lbl_1_data_1C = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_28 = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_34 = { 0xFF, 0xFF, 0xFF, 0xFF };
M675_FOG lbl_1_data_38[2] = {
    { 0, 1, 0, 20.0f, 10000.0f, { 0xC0, 0xC0, 0xC0, 0x00 } },
    { -1 },
};
M675_SNDPARAM lbl_1_data_68[2] = {
    { 0xFFFF, 32, 96, 32, 64, 110, 2400.0f, 1900.0f, 1400.0f },
    { 0 },
};
MGSEQ_PARAM lbl_1_data_B0 = {
    15,
    1,
    fn_1_2D4,
    fn_1_310,
    fn_1_4AC,
    fn_1_520,
    fn_1_57C,
    fn_1_610,
    fn_1_6F4,
    fn_1_80C,
    fn_1_890,
};
HuVecF lbl_1_data_D8 = { 0.0f, 200.0f, 500.0f };
HuVecF lbl_1_data_E4 = { 0.1f, -1.0f, -0.35f };

OMOBJ *lbl_1_bss_2D8;
OMOBJ *lbl_1_bss_2D4;
OMOBJ *lbl_1_bss_2D0;
OMOBJ *lbl_1_bss_2CC;
OMOBJ *lbl_1_bss_2C8;
s32 lbl_1_bss_188[80];
s32 lbl_1_bss_48[80];

HuVecF lbl_1_data_F0 = { 0.0f, -1.0f, 0.0f };
GXColor lbl_1_data_FC = { 0, 0, 0, 0 };

/* @@PART1@@ */
/* Own-file scoring only: part 1's object.c functions that part 2 inlines */
OMOBJ *fn_1_7998(s32 type, s32 index)
{
    OMOBJ *obj;
    OMOBJ **list;
    s32 i;
    M675_WORK *work;

    for (list = lbl_1_bss_334, i = 0; i < 128; i++, list++) {
        obj = *list;
        if (obj != NULL) {
            work = obj->data;
            if (work->def->type == type && work->index == index) {
                return obj;
            }
        }
    }
    return NULL;
}

void fn_1_7A20(OMOBJ *obj, s32 motNo, s32 shapeF)
{
    M675_WORK *work = obj->data;
    M675_OBJ *base = &work->obj;
    s32 modelId;
    s32 motId;
    M675_MOTDEF *mot;

    if (base->motNo != motNo && motNo < 9) {
        motId = obj->mtnId[motNo];
        work->motCnt = 0;
        base->motTime = 0;
        if (motId == -1) {
            base->shiftF = 0;
        } else {
            mot = &work->def->mot[motNo];
            modelId = obj->mdlId[0];
            if (base->motNo < 0 || mot->shift == 0.0) {
                if (shapeF) {
                    Hu3DMotionShapeSet(modelId, motId);
                }
                Hu3DMotionSet(modelId, motId);
                Hu3DModelAttrSet(modelId, mot->attr);
            } else {
                if (shapeF) {
                    Hu3DMotionShapeSet(modelId, motId);
                }
                Hu3DMotionShiftSet(modelId, motId, 0.0f, 60.0f * mot->shift, mot->attr);
            }
            base->motNo = motNo;
        }
    }
}

void fn_1_7B58(OMOBJ *obj, s32 motNo)
{
    fn_1_7A20(obj, motNo, FALSE);
}

void fn_1_7C64(OMOBJ *obj, s32 motNo)
{
    fn_1_7A20(obj, motNo, TRUE);
}

BOOL fn_1_7D88(OMOBJ *obj)
{
    s32 modelId = obj->mdlId[0];

    if (Hu3DMotionEndCheck(modelId) && Hu3DMotionShiftIDGet(modelId) < 0) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_7F64(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    M675_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    base->rot.y = fmodf(base->rot.y, 360.0);
    Hu3DModelPosSetV(modelId, &base->pos);
    Hu3DModelRotSetV(modelId, &base->rot);
}

void fn_1_8020(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    M675_OBJ *base = &work->obj;

    if (base->shiftF) {
        if (fn_1_7D88(obj)) {
            base->shiftF = 0;
            base->unk100 = 0;
        }
    } else {
        base->unk100 = 0;
    }
    work->motCnt++;
}

void fn_1_8394(s32 frame, HuVecF *pos, HuVecF *rot)
{
    OMOBJ *obj = lbl_1_bss_330;
    M675_WORK *work = obj->data;
    HuVecF *path = work->data;
    s32 modelId = obj->mdlId[0];
    s32 no = Hu3DMotionTimeGet(modelId);

    no += frame;
    if (no >= work->unk1DC) {
        no -= work->unk1DC - 1;
    }
    if (no < 0) {
        no += work->unk1DC - 1;
    }
    if (no >= work->unk1DC) {
        no = work->unk1DC - 1;
    }
    if (no > work->unk1E0) {
        no = work->unk1E0;
    }
    if (no < 0) {
        no = 0;
    }
    if (pos != NULL) {
        *pos = path[no * 2];
    }
    if (rot != NULL) {
        *rot = path[no * 2 + 1];
    }
}

void fn_1_8AC4(s32 value)
{
    OMOBJ *obj = fn_1_7998(0, 2);
    M675_WORK *work;

    if (obj != NULL) {
        work = obj->data;
        work->unk1DC = value;
    }
}

/* @@PART2@@ */
/* object.c (continued) */
s32 lbl_1_bss_320;
s32 lbl_1_bss_31C;
s32 lbl_1_bss_318;

typedef s32 (*M675_ACTFUNC)(M675_OBJ *work);

M675_BALLFUNC lbl_1_data_794[5] = {
    fn_1_A274,
    fn_1_A448,
    fn_1_A5B4,
    fn_1_A8EC,
    fn_1_AA48,
};
HuVecF lbl_1_data_7A8 = { 400.0f, 200.0f, 1500.0f };
M675_ACTFUNC lbl_1_data_7E4[4] = {
    fn_1_BE60,
    fn_1_C0B8,
    fn_1_C29C,
    fn_1_C0B8,
};
HuVecF lbl_1_data_7F4 = { 50.0f, 180.0f, 0.0f };
HuVecF lbl_1_data_800 = { 0.0f, 180.0f, 0.0f };
HuVecF lbl_1_data_80C = { -500.0f, 0.0f, -1000.0f };
OMOBJ **lbl_1_data_834[5] = {
    &lbl_1_bss_32C,
    &lbl_1_bss_328,
    &lbl_1_bss_324,
    &lbl_1_bss_32C,
    &lbl_1_bss_32C,
};
OMOBJ **lbl_1_data_848[3] = {
    &lbl_1_bss_32C,
    &lbl_1_bss_328,
    &lbl_1_bss_324,
};

void fn_1_9AF0(OMOBJ *obj, s32 dataNum, s32 type, float ofsY, float height)
{
    M675_WORK *work = obj->data;
    s32 num = obj->work[0];
    M675_BALL *ball;
    M675_COL *col;
    s32 size;
    s32 i;

    size = num * sizeof(M675_BALL);
    ball = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(ball, 0, size);
    work->ball = ball;
    for (i = 0; i < num; i++, ball++) {
        ball->modelId = fn_1_45C4(fn_1_A38(dataNum));
        Hu3DModelAttrSet(ball->modelId, HU3D_ATTR_DISPOFF);
        ball->ofsY = ofsY;
        ball->height = height;
        col = &ball->col;
        col->flag = 0;
        col->mask = 8;
        col->type = type;
        col->no = i;
        col->unk10 = 0;
        col->obj = obj;
        col->func = NULL;
        col->hook = NULL;
        col->pos = &ball->pos;
        col->vel = &ball->vel;
        col->oldPos = *col->pos;
        col->radius = 30.0f;
        col->unk3C = 1.0f;
        fn_1_10170(col);
    }
}

void fn_1_9C3C(s32 playerNo, HuVecF *out)
{
    HuVecF pos;

    fn_1_F0B0(playerNo, &pos.x, &pos.y);
    pos.z = 1200.0f;
    pos.y = pos.y - 10.0;
    Hu3D2Dto3D(&pos, 1, out);
}

void fn_1_9CAC(OMOBJ *obj)
{
    lbl_1_bss_32C = obj;
    obj->work[0] = 32;
    fn_1_9AF0(obj, 1, 3, 50.0f, 0.0f);
    obj->objFunc = fn_1_A0F0;
}

void fn_1_9E18(OMOBJ *obj)
{
    lbl_1_bss_328 = obj;
    obj->work[0] = 8;
    fn_1_9AF0(obj, 2, 4, -10.0f, 0.0f);
    obj->objFunc = fn_1_A0F0;
}

void fn_1_9F84(OMOBJ *obj)
{
    lbl_1_bss_324 = obj;
    obj->work[0] = 8;
    fn_1_9AF0(obj, 23, 5, 100.0f, -80.0f);
    obj->objFunc = fn_1_A0F0;
}

void fn_1_A0F0(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    M675_BALL *ball = work->ball;
    s32 num = obj->work[0];
    s32 i;
    HuVecF pos;

    for (i = 0; i < num; i++, ball++) {
        if (ball->mode != 0) {
            lbl_1_data_794[ball->type](ball);
            if (ball->type != 2 && ball->mode != 0 && ball->fallF != 0 && ball->pos.y < 200.0 + ball->height) {
                pos = ball->pos;
                pos.y = 200.0f;
                fn_1_E4F8(&pos, 10.0f, 4);
                fn_1_AD98(ball);
                ball->mode = 0;
            } else {
                PSVECAdd(&ball->pos, &ball->vel, &ball->pos);
                PSVECAdd(&ball->rot, &ball->rotVel, &ball->rot);
                Hu3DModelPosSet(ball->modelId, ball->pos.x, ball->pos.y + ball->ofsY, ball->pos.z);
                Hu3DModelRotSetV(ball->modelId, &ball->rot);
                Hu3DModelScaleSet(ball->modelId, ball->scale, ball->scale, ball->scale);
            }
        }
    }
}

void fn_1_A274(M675_BALL *ball)
{
    switch (ball->mode) {
        case 1:
            fn_1_ACB0(ball);
            ball->mode++;
            ball->fallF = 1;
            ball->vel.y = -19.166666f;
        case 2:
            if (ball->col.hitF == 0) {
                break;
            }
            ball->mode++;
            ball->time = 0.0f;
            ball->fallF = 0;
            ball->vel.y = 0.0f;
            ball->rotVel.y = 10.0f;
            ball->start = ball->pos;
            fn_1_9C3C(ball->no, &ball->target);
            ball->col.flag &= ~1;
            HuAudFXPlayPan(0x8B3, lbl_1_data_740[ball->no]);
            break;
        case 3:
            ball->time += 0.05;
            fn_1_4BB4(&ball->start, &ball->target, ball->time, &ball->pos);
            if (ball->time < 1.0) {
                break;
            }
            fn_1_EF88(ball->no, 1);
            fn_1_AD98(ball);
            ball->mode = 0;
            break;
    }
}

void fn_1_A448(M675_BALL *ball)
{
    switch (ball->mode) {
        case 1:
            fn_1_ACB0(ball);
            ball->mode++;
            ball->count = 10;
            ball->fallF = 1;
            ball->vel.y = -19.166666f;
        case 2:
            if (ball->col.hitF == 0) {
                break;
            }
            ball->mode++;
            ball->time = 0.0f;
            ball->count = 5;
            ball->fallF = 0;
            ball->vel.y = 0.0f;
            fn_1_AD98(ball);
            HuAudFXPlayPan(0x8B4, lbl_1_data_740[ball->no]);
            break;
        case 3:
            if ((ball->time -= 1.0) >= 0.0) {
                break;
            }
            ball->time = 9.0f;
            fn_1_D3DC(3, ball->no, &ball->pos);
            if (--ball->count > 0) {
                break;
            }
            ball->mode = 0;
            break;
    }
}

void fn_1_A5B4(M675_BALL *ball)
{
    HuVecF pos;

    switch (ball->mode) {
        case 1:
            fn_1_ACB0(ball);
            ball->mode++;
            ball->count = 0;
            ball->fallF = 1;
            ball->vel.y = -19.166666f;
            ball->rot.y = 90.0f;
            ball->rot.z = 90.0f;
            ball->rotVel.z = 8.0f;
        case 2:
            if (ball->col.hitF != 0) {
                ball->mode++;
                ball->time = 0.0f;
                ball->fallF = 0;
                ball->vel.x = -6.6666665f;
                ball->vel.y = 13.333333f;
                ball->vel.z = 6.6666665f;
                ball->col.flag &= ~1;
                HuAudFXPlayPan(0x8B5, lbl_1_data_740[ball->no]);
            } else if (ball->pos.y < 200.0 + ball->height) {
                ball->mode++;
                ball->time = 0.0f;
                ball->fallF = 0;
                ball->vel.x = 3.3333333f;
                ball->vel.y = 13.333333f;
                ball->vel.z = 6.6666665f;
                ball->rotVel.z = -10.0f;
                ball->col.flag &= ~1;
                pos = ball->pos;
                pos.y = 200.0f;
                fn_1_E4F8(&pos, 20.0f, 3);
            }
            break;
        case 3:
            if ((++ball->count & 1) == 0) {
                Hu3DModelAttrSet(ball->modelId, HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrReset(ball->modelId, HU3D_ATTR_DISPOFF);
            }
            ball->vel.y -= 1.0896277777777779;
            ball->vel.x *= 0.98;
            ball->vel.z *= 0.98;
            if (ball->vel.y >= 0.0) {
                break;
            }
            if (ball->pos.y > 200.0 + ball->height) {
                break;
            }
            pos = ball->pos;
            pos.y = 200.0f;
            fn_1_E4F8(&pos, 20.0f, 4);
            fn_1_AD98(ball);
            ball->mode = 0;
            break;
    }
}

void fn_1_A8EC(M675_BALL *ball)
{
    switch (ball->mode) {
        case 1:
            fn_1_ACB0(ball);
            ball->mode++;
            ball->time = 0.0f;
            ball->rotVel.y = 10.0f;
            ball->start = ball->pos;
            fn_1_9C3C(ball->no, &ball->target);
            ball->col.flag &= ~1;
            break;
        case 2:
            ball->time += 0.05;
            fn_1_4BB4(&ball->start, &ball->target, ball->time, &ball->pos);
            if (ball->time < 1.0) {
                break;
            }
            fn_1_EF88(ball->no, 1);
            fn_1_AD98(ball);
            ball->mode = 0;
            break;
    }
}

void fn_1_AA48(M675_BALL *ball)
{
    ball->mode == 1;
    switch (ball->mode) {
        case 1:
            fn_1_ACB0(ball);
            ball->mode++;
            ball->fallF = 1;
            ball->vel.y = -19.166666f;
        case 2:
            if (ball->col.hitF == 0) {
                break;
            }
            ball->mode++;
            ball->time = 0.0f;
            ball->fallF = 0;
            ball->vel.y = 0.0f;
            ball->rotVel.y = 10.0f;
            ball->start = ball->pos;
            fn_1_9C3C(ball->no, &ball->target);
            ball->col.flag &= ~1;
            HuAudFXPlayPan(0x8B3, lbl_1_data_740[ball->no]);
            break;
        case 3:
            ball->time += 0.05;
            fn_1_4BB4(&ball->start, &ball->target, ball->time, &ball->pos);
            if (ball->time < 1.0) {
                break;
            }
            fn_1_EF88(ball->no, 1);
            fn_1_AD98(ball);
            ball->mode = 0;
            break;
    }
    ball->vel.y = -19.166666f;
    ball->rot.y = 180.0f;
    ball->rot.z = -190.0f;
    if (ball->pos.y < 700.0) {
        lbl_1_bss_320 = 1;
    }
    if (ball->pos.y < 400.0) {
        fn_1_AD98(ball);
        ball->mode = 0;
    }
}

void fn_1_ACB0(M675_BALL *ball)
{
    ball->scale = 1.0f;
    ball->vel.x = 0.0f;
    ball->vel.y = 0.0f;
    ball->vel.z = 0.0f;
    ball->rot.x = 0.0f;
    ball->rot.y = 0.0f;
    ball->rot.z = 0.0f;
    ball->rotVel.x = 0.0f;
    ball->rotVel.y = 0.0f;
    ball->rotVel.z = 0.0f;
    ball->col.flag = 1;
    ball->col.hitF = 0;
    Hu3DModelAttrReset(ball->modelId, HU3D_ATTR_DISPOFF);
}

void fn_1_AD98(M675_BALL *ball)
{
    ball->col.flag &= ~1;
    Hu3DModelAttrSet(ball->modelId, HU3D_ATTR_DISPOFF);
}

void fn_1_ADDC(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    M675_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    fn_1_7B58(obj, 0);
    Hu3DModelShadowMapSet(modelId);
    work->shadowPos = base->pos;
    base->shadow.dispF = 1;
    base->shadow.radius = 60.0f;
    base->shadow.pos = &work->shadowPos;
    fn_1_E918(&base->shadow);
    obj->objFunc = fn_1_AF38;
}

void fn_1_AF38(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    M675_OBJ *base = &work->obj;
    OMOBJ *shipObj;
    M675_OBJ *ship;

    fn_1_74C8(base);
    fn_1_61F4(base);
    switch (work->mode) {
        case 0:
            work->mode++;
            base->mode = 0;
        case 1:
            if (fn_1_B330(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 2:
            if (fn_1_BA58(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 3:
            if (fn_1_BBDC(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 4:
            if (fn_1_BD84(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
    }
    fn_1_D148(obj);
    PSVECAdd(&base->pos, &base->vel, &base->pos);
    if (base->rideF) {
        shipObj = fn_1_7998(0, 2);
        if (shipObj != NULL) {
            ship = shipObj->data;
            base->pos = ship->pos;
        }
    }
    fn_1_B114(obj);
}

void fn_1_B114(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    M675_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];
    HuVecF pos;

    base->rot.y = fmodf(base->rot.y, 360.0);
    PSVECAdd(&base->pos, &base->ofs, &pos);
    Hu3DModelPosSetV(modelId, &pos);
    Hu3DModelRotSetV(modelId, &base->rot);
    work->shadowPos = pos;
    if (base->unk108) {
        if (pos.z > 600.0) {
            work->shadowPos.y = 220.0f;
        } else if (pos.z > 300.0) {
            work->shadowPos.y = 200.0f;
        } else if (pos.z > -100.0) {
            work->shadowPos.y = 180.0f;
        } else if (pos.z > -500.0) {
            work->shadowPos.y = 10000.0f;
        } else {
            work->shadowPos.y = 0.0f;
        }
    }
    fn_1_8020(obj);
}

s32 fn_1_B330(M675_OBJ *base)
{
    M675_WORK *work = (M675_WORK *)base;
    s32 ret = FALSE;
    OMOBJ *obj;
    M675_OBJ *other;

    switch (base->mode) {
        case 0:
            lbl_1_bss_31C = 1;
            base->mode++;
            base->time = 0;
            base->pos = lbl_1_data_7A8;
            base->rot.y = 180.0f;
        case 1:
            base->mode++;
            base->time = 0;
            base->actMode = 0;
            obj = fn_1_7998(1, 1);
            if (obj != NULL) {
                other = obj->data;
                base->targetPos = other->pos;
                base->targetPos.x += 140.0;
            }
        case 2:
            if (!fn_1_CDF4(base, 1.0896277f, 500.0f, 12, FALSE)) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->actMode = 0;
            base->targetRotY = 270.0f;
        case 3:
            fn_1_C7E0(base, 0.3f);
            if (++base->time < 30) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->timer = 12.0f;
            base->actMode = 0;
            base->targetRotY = 10.0f;
            fn_1_6210(base, 8, 1.0f);
        case 4:
            if (base->time < 9) {
                base->ofs.x += 0.2 * (-30.0 - base->ofs.x);
            } else {
                base->ofs.x += 0.2 * -base->ofs.x;
                fn_1_C7E0(base, 0.2f);
            }
            if ((base->timer -= 1.0) > 0.0) {
                break;
            }
            base->timer = 8.0f;
            fn_1_D494(5, 0);
            if (++base->time < 10) {
                break;
            }
            base->mode++;
            base->time = 0;
        case 5:
            fn_1_C7E0(base, 0.2f);
            if (!lbl_1_bss_320) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_6210(base, 7, 1.0f);
            base->shiftF = 1;
        case 6:
            if (++base->time > 240) {
                lbl_1_bss_318 = 1;
            }
            if (base->shiftF) {
                break;
            }
            base->mode++;
            base->time = 0;
            lbl_1_bss_318 = 1;
            base->actMode = 0;
            obj = fn_1_7998(1, 1);
            if (obj != NULL) {
                other = obj->data;
                base->targetPos = other->pos;
                base->targetPos.x += 60.0;
                base->targetPos.y += 150.0;
            }
        case 7:
            if (!fn_1_CDF4(base, 1.0896277f, 200.0f, 0, TRUE)) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->unk108 = 1;
            fn_1_D494(5, 1);
            base->actMode = 0;
            obj = fn_1_7998(1, 2);
            if (obj != NULL) {
                other = obj->data;
                base->targetPos = other->pos;
                base->targetPos.x -= 60.0;
                base->targetPos.y += 300.0;
            }
        case 8:
            if (!fn_1_CDF4(base, 1.0896277f, 200.0f, 0, FALSE)) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->unk108 = 1;
            base->actMode = 0;
            base->targetPos = work->startPos;
            fn_1_D494(6, 0);
        case 9:
            if (!fn_1_CDF4(base, 1.0896277f, 500.0f, 18, FALSE)) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->actMode = 0;
            base->targetRotY = 0.0f;
        case 10:
            if (!fn_1_C7E0(base, 0.3f)) {
                break;
            }
            base->mode++;
            base->time = 0;
            lbl_1_bss_31C = 0;
        case 11:
            if (MgSeqModeGet() != 5) {
                break;
            }
            base->mode++;
            base->time = 0;
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

s32 fn_1_BA58(M675_OBJ *base)
{
    M675_WORK *work = (M675_WORK *)base;
    s32 ret = FALSE;
    s32 num = 4;
    s32 next;

    switch (base->mode) {
        case 0:
            base->mode++;
            base->time = 0;
            work->unk1DC = 0;
        case 1:
            if (fn_1_A50()) {
                base->mode = 3;
                break;
            }
            base->mode++;
            base->subMode = 0;
            next = work->unk1DC + 1;
            if (work->unk1DC == next) {
                next++;
            }
            if (next >= num) {
                next = 0;
            }
            work->unk1DC = next;
        case 2:
            if (lbl_1_data_7E4[work->unk1DC](base)) {
                base->mode--;
            }
        case 3:
            if (MgSeqModeGet() != 7) {
                break;
            }
            if (0.0 != base->vel.y) {
                break;
            }
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_6210(base, 0, 1.0f);
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

s32 fn_1_BBDC(M675_OBJ *base)
{
    s32 ret = FALSE;

    switch (base->mode) {
        case 0:
            base->mode++;
        case 1:
            if (fn_1_4A48(&base->pos, &lbl_1_data_7F4) > 500.0) {
                base->mode++;
            } else {
                base->mode += 3;
            }
            break;
        case 2:
            base->mode++;
            base->actMode = 0;
            base->targetPos = lbl_1_data_7F4;
        case 3:
            if (!fn_1_CDF4(base, 1.0896277f, 800.0f, 18, TRUE)) {
                break;
            }
            base->mode++;
        case 4:
            base->mode++;
            base->rideF = 0;
            base->actMode = 0;
            base->targetRotY = 0.0f;
            base->targetPos = lbl_1_data_7F4;
        case 5:
            if (!fn_1_C94C(base, 6.6666665f)) {
                break;
            }
            base->mode++;
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

s32 fn_1_BD84(M675_OBJ *base)
{
    s32 ret = FALSE;

    switch (base->mode) {
        case 0:
            base->mode++;
        case 1:
            if (!fn_1_B6C()) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_6210(base, 6, 1.0f);
        case 2:
            if (++base->time < 78) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_3C70(0x3A7, &base->pos);
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

s32 fn_1_BE60(M675_OBJ *base)
{
    s32 ret = FALSE;
    float speed = 2.0f;
    float angle;
    float ofs;

    switch (base->subMode) {
        case 0:
            base->subMode++;
            base->actMode = 0;
            base->targetPos = lbl_1_data_800;
        case 1:
            if (!fn_1_CDF4(base, 1.0896277f, 800.0f, 18, TRUE)) {
                break;
            }
            base->subMode++;
            base->subTime = 0;
            base->actMode = 0;
            base->targetRotY = 0.0f;
            if ((s32)frand() & 1) {
                base->subMode++;
            }
        case 2:
            speed = -speed;
        case 3:
            angle = base->subTime * speed;
            ofs = 100.0 * (3.0 * sin(M_PI * angle / 180.0));
            base->targetPos.x = lbl_1_data_800.x + ofs;
            fn_1_C94C(base, 6.6666665f);
        case 4:
            if (++base->subTime < 180) {
                break;
            }
            base->subMode = -1;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_6210(base, 0, 1.0f);
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

s32 fn_1_C0B8(M675_OBJ *base)
{
    s32 ret = FALSE;

    switch (base->subMode) {
        case 0:
            base->subMode++;
            base->actMode = 0;
            base->targetPos = lbl_1_data_80C;
        case 1:
            if (!fn_1_CDF4(base, 1.0896277f, 800.0f, 18, TRUE)) {
                break;
            }
            base->subMode++;
            base->actMode = 0;
            base->targetRotY = 30.0f;
        case 2:
            if (!fn_1_C7E0(base, 0.2f)) {
                break;
            }
            base->subMode++;
            base->subTime = 0;
            base->seTime = 0;
            base->actMode = 0;
        case 3:
            fn_1_6210(base, 2, 1.0f);
            if (--base->seTime <= 0) {
                HuAudFXPlayVolPan(0x3A7, 72, fn_1_32EC(&base->pos));
                base->seTime = 72;
            }
        case 4:
            if (++base->subTime < 120) {
                break;
            }
            base->subMode = -1;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_6210(base, 0, 1.0f);
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

s32 fn_1_C29C(M675_OBJ *base)
{
    s32 ret = FALSE;
    float gravity = 1.0896277f;
    HuVecF rot;
    s32 frame;

    switch (base->subMode) {
        case 0:
            base->subMode++;
            fn_1_8394(0, &base->targetPos, &rot);
            base->targetRotY = fn_1_49AC(&base->pos, &base->targetPos);
        case 1:
            base->rot.y = fn_1_47DC(base->rot.y, base->targetRotY, 0.2f);
            if (fabs(fn_1_48F8(base->rot.y, base->targetRotY)) > 3.0) {
                break;
            }
            base->rot.y = base->targetRotY;
            base->subMode++;
            base->actMode = 0;
            frame = fn_1_4C0C(&base->pos, &base->targetPos, gravity, 800.0f, &base->vel);
            fn_1_8394(frame, &base->targetPos, &rot);
        case 2:
            if (base->vel.y < 0.0 && base->pos.y - base->targetPos.y < 120.0) {
                fn_1_8AC4(1);
            }
            if (!fn_1_CDF4(base, gravity, 800.0f, 0, FALSE)) {
                break;
            }
            base->subMode++;
            base->subTime = 0;
            base->rideF = 1;
        case 3:
            if (++base->subTime < 18) {
                break;
            }
            base->subMode++;
            base->actMode = 0;
            base->targetRotY = 30.0f;
        case 4:
            if (!fn_1_C7E0(base, 0.2f)) {
                break;
            }
            base->subMode++;
            base->subTime = 0;
            base->actMode = 0;
        case 5:
            fn_1_6210(base, 1, 1.0f);
        case 6:
            if (++base->subTime < 120) {
                break;
            }
            base->subMode = -1;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_6210(base, 0, 1.0f);
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

s32 fn_1_C7E0(M675_OBJ *base, float rate)
{
    s32 ret = FALSE;

    switch (base->actMode) {
        case 0:
            base->actMode++;
            if (fabs(fn_1_48F8(base->rot.y, base->targetRotY)) > 30.0) {
                fn_1_6210(base, 3, 1.0f);
            }
        case 1:
            base->rot.y = fn_1_47DC(base->rot.y, base->targetRotY, rate);
            if (fabs(fn_1_48F8(base->rot.y, base->targetRotY)) > 3.0) {
                break;
            }
            base->rot.y = base->targetRotY;
            fn_1_6210(base, 0, 1.0f);
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

s32 fn_1_C94C(M675_OBJ *base, float speed)
{
    s32 motStand = 0;
    s32 motWalk = 3;
    float dx = base->targetPos.x - base->pos.x;
    float dz = base->targetPos.z - base->pos.z;
    float dist = sqrtf(dx * dx + dz * dz);
    float angle;
    float velX;
    float velZ;

    if (dist < 30.0) {
        base->vel.x *= 0.8;
        base->vel.z *= 0.8;
        base->rot.y = fn_1_47DC(base->rot.y, base->targetRotY, 0.2f);
        if (fabs(fn_1_48F8(base->rot.y, base->targetRotY)) > 3.0) {
            return FALSE;
        }
        fn_1_6210(base, motStand, 1.0f);
        base->rot.y = base->targetRotY;
        base->vel.x = 0.0f;
        base->vel.y = 0.0f;
        base->vel.z = 0.0f;
        return TRUE;
    }
    angle = 180.0 * (atan2(dx, dz) / M_PI);
    base->rot.y = fn_1_47DC(base->rot.y, angle, 0.3f);
    if (dist < 50.0) {
        speed *= 0.5;
    }
    velX = speed * sin(M_PI * angle / 180.0);
    base->vel.x += 0.3 * (velX - base->vel.x);
    velZ = speed * cos(M_PI * angle / 180.0);
    base->vel.z += 0.3 * (velZ - base->vel.z);
    base->walkDist += speed;
    if (base->walkDist > 100.0) {
        base->walkDist -= 100.0;
        HuAudFXPlayVolPan(0x3A5, 72, fn_1_32EC(&base->pos));
    }
    fn_1_6210(base, motWalk, 1.0f);
    return FALSE;
}

s32 fn_1_CDF4(M675_OBJ *base, float gravity, float height, s32 wait, s32 turnF)
{
    s32 ret = FALSE;
    HuVecF pos;

    switch (base->actMode) {
        case 0:
            base->actMode++;
            base->actTime = 0;
            base->targetRotY = fn_1_49AC(&base->pos, &base->targetPos);
        case 1:
            if (turnF) {
                base->rot.y = fn_1_47DC(base->rot.y, base->targetRotY, 0.2f);
                if (fabs(fn_1_48F8(base->rot.y, base->targetRotY)) > 3.0) {
                    break;
                }
                base->rot.y = base->targetRotY;
            }
            base->actMode++;
            base->actTime = 7;
            fn_1_6210(base, 4, 1.0f);
        case 2:
            if (!turnF) {
                base->rot.y = fn_1_47DC(base->rot.y, base->targetRotY, 0.2f);
            }
            if (--base->actTime > 0) {
                break;
            }
            base->actMode++;
            base->actTime = fn_1_4C0C(&base->pos, &base->targetPos, gravity, height, &base->vel);
            base->unk108 = 1;
            base->rideF = 0;
            fn_1_3C70(0x3E1, &base->pos);
        case 3:
            if (!turnF) {
                base->rot.y = fn_1_47DC(base->rot.y, base->targetRotY, 0.2f);
            }
            base->vel.y -= gravity;
            if (base->actTime == 7) {
                fn_1_6210(base, 5, 1.0f);
            }
            if (--base->actTime > 0) {
                break;
            }
            base->actMode++;
            base->actTime = 0;
            base->unk108 = 0;
            base->pos = base->targetPos;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_6210(base, 5, 1.0f);
            if (base->pos.y < 300.0) {
                pos = base->pos;
                pos.y += 10.0;
                CharEffectDustCreate(-1, 1.0f, &pos);
            }
        case 4:
            if (++base->actTime < wait) {
                break;
            }
            base->actMode++;
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

void fn_1_D148(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    M675_OBJ *base = &work->obj;

    if (base->nextMotNo != -1) {
        fn_1_7B58(obj, base->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], base->nextMotSpeed);
    }
}

void fn_1_D278(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    M675_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    fn_1_74FC(base, modelId);
    fn_1_7F64(obj);
    fn_1_8020(obj);
}

s32 fn_1_D3BC(void)
{
    return lbl_1_bss_31C;
}

s32 fn_1_D3CC(void)
{
    return lbl_1_bss_318;
}

void fn_1_D3DC(s32 type, s32 no, HuVecF *pos)
{
    OMOBJ *obj;
    M675_WORK *work;
    M675_BALL *ball;
    s32 num;
    s32 i;

    if (type >= 0 && type < sizeof(lbl_1_data_834) / sizeof(lbl_1_data_834[0])) {
        obj = *lbl_1_data_834[type];
        num = obj->work[0];
        work = obj->data;
        ball = work->ball;
        for (i = 0; i < num; i++, ball++) {
            if (ball->mode == 0) {
                ball->mode = 1;
                ball->fallF = 0;
                ball->type = type;
                ball->no = no;
                ball->pos = *pos;
                break;
            }
        }
    }
}

void fn_1_D494(s32 no, s32 unk)
{
    OMOBJ *obj = fn_1_7998(1, no & 3);
    M675_WORK *work;

    if (obj != NULL) {
        work = obj->data;
        work->unk1DC = (no < 4) ? 1 : 2;
        work->unk29C = unk;
    }
}

HuVecF *fn_1_D550(s32 type, s32 no)
{
    OMOBJ *obj;
    M675_WORK *work;
    M675_BALL *ball;
    s32 num;
    s32 i;
    HuVecF *pos = NULL;

    if (type < 0) {
        return NULL;
    }
    if (type >= sizeof(lbl_1_data_848) / sizeof(lbl_1_data_848[0])) {
        return NULL;
    }
    obj = *lbl_1_data_848[type];
    num = obj->work[0];
    work = obj->data;
    ball = work->ball;
    for (i = 0; i < num; i++, ball++) {
        if (ball->mode != 0 && ball->fallF != 0 && ball->type == type && ball->no == no) {
            if (pos == NULL) {
                pos = &ball->pos;
            } else if (ball->pos.y < pos->y) {
                pos = &ball->pos;
            }
        }
    }
    return pos;
}

/* draw.c */
OMOBJMAN *lbl_1_bss_53C;
OMOBJ *lbl_1_bss_538;

GXColor lbl_1_data_858[2] = {
    { 0xC0, 0xC0, 0xC0, 0x60 },
    { 0x90, 0x90, 0xD0, 0x60 },
};

void fn_1_D638(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M675_DRAWWORK *work;

    lbl_1_bss_53C = objman;
    obj = omAddObjEx(lbl_1_bss_53C, 16, 3, 0, -1, fn_1_D6F4);
    lbl_1_bss_538 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_DRAWWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M675_DRAWWORK));
    fn_1_D708(obj);
    fn_1_D9A4(obj);
    fn_1_DCD8(obj);
}

void fn_1_D6F0(void)
{
}

void fn_1_D6F4(OMOBJ *obj)
{
    obj->objFunc = fn_1_D704;
}

void fn_1_D704(OMOBJ *obj)
{
}

void fn_1_D708(OMOBJ *obj)
{
    M675_DRAWWORK *work = obj->data;
    HU3D_PARTICLE_DATA *data;
    s16 modelId;
    HU3D_PARTICLE *particle;
    s32 i;
    ANIMDATA *anim;

    work->color = lbl_1_data_858[0];
    anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_A38(17), HU_MEMNUM_OVL, HEAP_MODEL));
    modelId = Hu3DParticleCreate(anim, 128);
    obj->mdlId[0] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleBlendModeSet(modelId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DParticleHookSet(modelId, fn_1_D840);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_D840(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    OMOBJ *obj = lbl_1_bss_538;
    M675_DRAWWORK *work = obj->data;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->scale += 3.0f;
            data->color.a -= 2;
            if (data->color.a < 5) {
                data->time = -1;
                data->scale = 0.0f;
            } else {
                data->pos.x += data->accel.x;
                data->pos.y += data->accel.y;
                data->pos.z += data->accel.z;
                data->accel.x *= 0.9;
                data->accel.y -= 0.2;
                data->accel.z *= 0.9;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_D9A4(OMOBJ *obj)
{
    ANIMDATA *anim;
    s16 modelId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_A38(18), HU_MEMNUM_OVL, HEAP_MODEL));
    modelId = Hu3DParticleCreate(anim, 64);
    obj->mdlId[1] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleColSet(modelId, 218, 203, 158);
    Hu3DParticleBlendModeSet(modelId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DParticleHookSet(modelId, fn_1_DAC4);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_DAC4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->scale = 10.0 + 10.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
                data->zRot = 0.0f;
                data->color.a = 180;
            case 1:
                data->scale += 4.0;
                data->zRot += 0.008726646192371845;
                data->color.a -= 4;
                if (data->pos.y < -100.0 || data->scale <= 0.0f || data->color.a > 240) {
                    data->time = -1;
                    data->scale = 0.0f;
                } else {
                    PSVECAdd(&data->pos, &data->accel, &data->pos);
                    data->accel.x *= 0.95;
                    data->accel.y -= 0.05;
                    data->accel.z *= 0.95;
                }
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_DCD8(OMOBJ *obj)
{
    s16 modelId;
    HU3D_MODEL *model;
    M675_SHADOWWORK *work;
    s32 i;
    float angle;

    modelId = Hu3DHookFuncCreate(fn_1_DE14);
    obj->mdlId[2] = modelId;
    Hu3DModelLayerSet(modelId, 4);
    model = &Hu3DData[modelId];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_SHADOWWORK), HU_MEMNUM_OVL);
    model->hookData = work;
    memset(work, 0, sizeof(M675_SHADOWWORK));
    for (i = 0, angle = 0.0f; i < 10; i++, angle += 36.0f) {
        work->sinTbl[i] = sin(M_PI * angle / 180.0);
        work->cosTbl[i] = cos(M_PI * angle / 180.0);
    }
}

void fn_1_DE14(HU3D_MODEL *model, Mtx *mtx)
{
    M675_SHADOWWORK *work = model->hookData;
    float *sinTbl = work->sinTbl;
    float *cosTbl = work->cosTbl;
    s32 i;
    M675_SHADOW *shadow;
    float radius;
    Mtx mtxTrans;
    s32 j;
    float x;
    float z;
    float endX;
    float endZ;

    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    for (i = 0; i < 5; i++) {
        shadow = work->shadow[i];
        if (shadow != NULL && shadow->dispF) {
            radius = shadow->radius;
            PSMTXTrans(mtxTrans, shadow->pos->x, 3.0 + shadow->pos->y, shadow->pos->z);
            PSMTXConcat(*mtx, mtxTrans, mtxTrans);
            GXLoadPosMtxImm(mtxTrans, GX_PNMTX0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 12);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(0x80);
            for (j = 0; j < 10; j++) {
                z = radius * cosTbl[j];
                x = radius * sinTbl[j];
                GXPosition3f32(x, 0.0f, z);
                GXColor1u32(0x18);
            }
            endZ = cosTbl[0] * radius;
            endX = sinTbl[0] * radius;
            GXPosition3f32(endX, 0.0f, endZ);
            GXColor1u32(0x30);
            GXEnd();
        }
    }
}

void fn_1_E0F0(HuVecF *pos)
{
    OMOBJ *obj = lbl_1_bss_538;
    M675_DRAWWORK *work = obj->data;
    s16 modelId = obj->mdlId[0];
    HU3D_PARTICLE *particle = Hu3DData[modelId].hookData;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    float x;
    float z;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            x = 50.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            z = 50.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            data->pos.x = pos->x + x;
            data->pos.y = pos->y + 20.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->pos.z = pos->z + z;
            data->accel.x = 0.05 * x;
            data->accel.y = 3.0 + 0.2 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->accel.z = 0.05 * z;
            data->scale = 20.0 + 10.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->zRot = 360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->color = work->color;
            break;
        }
    }
}

void fn_1_E434(HuVecF *pos, HuVecF *vel)
{
    OMOBJ *obj = lbl_1_bss_538;
    s16 modelId = obj->mdlId[1];
    HU3D_PARTICLE *particle = Hu3DData[modelId].hookData;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            data->accel = *vel;
            break;
        }
    }
}

void fn_1_E4F8(HuVecF *pos, float radius, s32 num)
{
    s32 i;
    float x;
    float z;
    float angle;
    HuVecF effPos;
    HuVecF effVel;

    for (i = 0; i < num; i++) {
        angle = 360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        x = sin(M_PI * angle / 180.0);
        z = cos(M_PI * angle / 180.0);
        effPos.x = pos->x + x * radius + 10.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        effPos.y = 3.0 + (pos->y + 3.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
        effPos.z = pos->z + z * radius + 10.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        effVel.x = 2.0 * x + (1.0 / 32768.0) * (float)((u16)frand() - 0x8000);
        effVel.y = 0.3 + 0.3 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        effVel.z = 2.0 * z + (1.0 / 32768.0) * (float)((u16)frand() - 0x8000);
        fn_1_E434(&effPos, &effVel);
    }
}

void fn_1_E918(M675_SHADOW *shadow)
{
    OMOBJ *obj = lbl_1_bss_538;
    s16 modelId = obj->mdlId[2];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M675_SHADOWWORK *work = model->hookData;
    M675_SHADOW **list;
    s32 i;

    for (list = work->shadow, i = 0; i < 5; i++, list++) {
        if (*list == NULL) {
            *list = shadow;
            break;
        }
    }
}

/* score.c */
OMOBJ *lbl_1_bss_540;

HuVecF lbl_1_data_860[4] = {
    { 76.0f, 416.0f, 0.0f },
    { 192.4f, 416.0f, 0.0f },
    { 383.6f, 416.0f, 0.0f },
    { 500.0f, 416.0f, 0.0f },
};

void fn_1_E9A8(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M675_SCOREWORK *work;

    obj = omAddObjEx(objman, 20, 0, 0, -1, fn_1_EA34);
    lbl_1_bss_540 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_SCOREWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M675_SCOREWORK));
}

void fn_1_EA30(void)
{
}

void fn_1_EA34(OMOBJ *obj)
{
    fn_1_EA98(obj);
    obj->objFunc = fn_1_EA70;
}

void fn_1_EA70(OMOBJ *obj)
{
    fn_1_ED00(obj);
}

void fn_1_EA98(OMOBJ *obj)
{
    M675_SCOREWORK *work = obj->data;
    s32 i;
    M675_SCOREENTRY *entry;
    ANIMDATA *anim;
    ANIMDATA *numAnim;
    s16 boxId;
    s16 grpId;
    s32 j;
    MGSCORE *score;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_A38(16), HU_MEMNUM_OVL, HEAP_MODEL));
    numAnim = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mgconst, 0x30), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 4; i++) {
        entry = &work->entry[i];
        boxId = MgScoreBoxCreateChar(120, 48, GwPlayerConf[i].charNo);
        entry->boxId = boxId;
        MgScoreBoxDispSet(boxId, FALSE);
        MgScoreBoxTPLvlSet(boxId, 0.0f);
        score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
        entry->score = score;
        MgScoreMaxDigitSet(score, 2);
        MgScoreDispOff(score);
        MgScoreColorSet(score, 255, 216, 21);
        MgScorePriSet(score, 10);
        entry->mode = 0;
        entry->scale = 1.0f;
        grpId = HuSprGrpCreate(2);
        entry->grpId = grpId;
        HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, 50, 0));
        HuSprPosSet(grpId, 0, -9.0f, 0.0f);
        HuSprGrpMemberSet(grpId, 1, HuSprCreate(numAnim, 50, 0));
        HuSprPosSet(grpId, 1, 6.0f, 0.0f);
        HuSprBankSet(grpId, 1, 15);
        HuSprColorSet(grpId, 1, 255, 255, 255);
        for (j = 0; j < 2; j++) {
            HuSprAttrSet(grpId, j, HUSPR_ATTR_NOANIM);
            HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
        }
        entry->x = lbl_1_data_860[i].x;
        entry->y = lbl_1_data_860[i].y;
        fn_1_EEFC(entry);
    }
}

void fn_1_ED00(OMOBJ *obj)
{
    M675_SCOREWORK *work = obj->data;
    s32 i;
    M675_SCOREENTRY *entry;
    s16 boxId;
    MGSCORE *score;
    s16 grpId;
    s32 j;

    switch (work->mode) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                entry = &work->entry[i];
                boxId = entry->boxId;
                MgScoreBoxDispSet(boxId, TRUE);
                MgScoreBoxTPLvlSet(boxId, 1.0f);
                score = entry->score;
                MgScoreDispOn(score);
                grpId = entry->grpId;
                for (j = 0; j < 2; j++) {
                    HuSprAttrReset(grpId, j, HUSPR_ATTR_DISPOFF);
                }
            }
            work->mode++;
        case 2:
            for (i = 0; i < 4; i++) {
                entry = &work->entry[i];
                switch (entry->mode) {
                    case 0:
                        break;
                    case 1:
                        entry->mode++;
                        entry->scale = 1.0f;
                    case 2:
                        if ((entry->scale += 0.2) < 1.8) {
                            break;
                        }
                        entry->mode++;
                    case 3:
                        if ((entry->scale -= 0.1) > 1.0) {
                            break;
                        }
                        entry->mode = 0;
                        entry->scale = 1.0f;
                        break;
                }
                score = entry->score;
                if (entry->value > 99) {
                    entry->value = 99;
                }
                MgScoreValueSet(score, entry->value);
                MgScoreDigitScaleSet(score, entry->scale, entry->scale);
            }
            break;
    }
}

void fn_1_EEFC(M675_SCOREENTRY *entry)
{
    float x = entry->x;
    float y = entry->y;

    MgScoreBoxPosSet(entry->boxId, x, y);
    MgScorePosSet(entry->score, 7.0f + x, y);
    HuSprGrpPosSet(entry->grpId, x, y);
}

void fn_1_EF88(s32 playerNo, s32 value)
{
    M675_SCOREWORK *work;
    M675_SCOREENTRY *entry;

    if (lbl_1_bss_540 != NULL) {
        work = lbl_1_bss_540->data;
        if (work->mode != 0) {
            entry = &work->entry[playerNo];
            value += entry->value;
            if (value > 99) {
                value = 99;
            }
            entry->value = value;
            entry->mode = 1;
        }
    }
}

void fn_1_F004(void)
{
    M675_SCOREWORK *work;

    if (lbl_1_bss_540 != NULL) {
        work = lbl_1_bss_540->data;
        if (work->mode == 0) {
            work->mode++;
        }
    }
}

s32 fn_1_F058(s32 playerNo)
{
    s32 value = 0;
    M675_SCOREWORK *work;

    if (lbl_1_bss_540 != NULL) {
        work = lbl_1_bss_540->data;
        value = work->entry[playerNo].value;
    }
    return value;
}

void fn_1_F0B0(s32 playerNo, float *x, float *y)
{
    M675_SCOREWORK *work;
    M675_SCOREENTRY *entry;

    if (lbl_1_bss_540 != NULL) {
        work = lbl_1_bss_540->data;
        entry = &work->entry[playerNo];
        *x = entry->x;
        *y = entry->y;
    }
}

s32 fn_1_F110(void)
{
    return 0;
}

/* hit.c */
OMOBJ *lbl_1_bss_548;

void fn_1_F118(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M675_HITWORK *work;

    obj = omAddObjEx(objman, 18, 0, 0, -1, fn_1_F1A4);
    lbl_1_bss_548 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_HITWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M675_HITWORK));
}

void fn_1_F1A0(void)
{
}

void fn_1_F1A4(OMOBJ *obj)
{
    obj->objFunc = fn_1_F268;
}

void fn_1_F1B4(OMOBJ *obj)
{
    M675_HITWORK *work = obj->data;
    s32 i;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (++work->time < 3) {
                break;
            }
            work->mode++;
            for (i = 0; i < 180; i++) {
                fn_1_F268(obj);
            }
            break;
        default:
            fn_1_F268(obj);
            break;
    }
}

void fn_1_F268(OMOBJ *obj)
{
    M675_HITWORK *work = obj->data;
    s32 i;
    s32 j;
    M675_COL *col;
    M675_COL *colA;
    M675_COL *other;
    M675_COL *colB;

    for (i = 0; i < 84; i++) {
        col = work->col[i];
        if (col != NULL) {
            col->unk10 != 0;
        }
    }
    for (i = 0; i < 84; i++) {
        col = work->col[i];
        if (col != NULL) {
            colA = col;
            if ((colA->flag & 1) && colA->unk10 == 0) {
                for (j = i + 1; j < 84; j++) {
                    other = work->col[j];
                    if (other != NULL) {
                        colB = other;
                        if ((colB->flag & 1) && (colA->mask & colB->mask) && (colA->skipObj == NULL || colA->skipObj != colB->obj)
                            && (colB->skipObj == NULL || colB->skipObj != colA->obj) && colB->unk10 == 0) {
                            fn_1_F4FC(col, other);
                        }
                    }
                }
                if (!(colA->flag & 2)) {
                    for (j = 0; j < 10; j++) {
                        other = (M675_COL *)work->field[j];
                        if (other != NULL) {
                            colB = other;
                            if ((colB->flag & 1) && (colA->mask & colB->mask) && (colA->skipObj == NULL || colA->skipObj != colB->obj)
                                && (colB->skipObj == NULL || colB->skipObj != colA->obj)) {
                                switch (colB->unk10) {
                                    case 10:
                                        fn_1_F8AC(col, (M675_FIELD *)other);
                                        break;
                                    case 11:
                                        fn_1_FE84(col, (M675_FIELD *)other);
                                        break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 84; i++) {
        col = work->col[i];
        if (col != NULL) {
            colA = col;
            if (colA->func != NULL) {
                colA->func(colA->obj);
            }
        }
    }
}

s32 fn_1_F4FC(M675_COL *col, M675_COL *other)
{
    HuVecF *posA = col->pos;
    HuVecF *posB = other->pos;
    float dx = posB->x - posA->x;
    float dy = posB->y - posA->y;
    float dz = posB->z - posA->z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    float radius = col->radius + other->radius;
    float dirX;
    float dirZ;

    if (radius > dist) {
        if (0.0 == dist) {
            dirX = 0.0f;
            dirZ = -1.0f;
        } else {
            dirX = dx / dist;
            dirZ = dz / dist;
        }
        if (0.0 != col->unk3C || 0.0 == other->unk3C) {
            col->pos->x += dx - dirX * radius;
            col->pos->z += dz - dirZ * radius;
        }
        if (0.0 != other->unk3C || 0.0 == col->unk3C) {
            other->pos->x += -dx + dirX * radius;
            other->pos->z += -dz + dirZ * radius;
        }
        if (col->hook != NULL) {
            col->hook(col, other);
        }
        if (other->hook != NULL) {
            other->hook(other, col);
        }
        return TRUE;
    }
    return FALSE;
}

s32 fn_1_F8AC(M675_COL *col, M675_FIELD *field)
{
    HuVecF *pos = col->pos;
    HuVecF *center = &field->pos;
    float bottom = center->y + field->ring.ofsY;
    float top = bottom + field->ring.height;
    float inRate = field->ring.inZ / field->ring.inX;
    float outRate = field->ring.outZ / field->ring.outX;
    float inRadius = inRate * (field->ring.inX - col->radius);
    float outRadius = outRate * (field->ring.outX + col->radius);
    float depthY;
    float inDx;
    float inDz;
    float inDist;
    float inDepth;
    float outDx;
    float outDz;
    float outDist;
    float outDepth;
    float radiusX;
    float radiusZ;
    float angle;

    if (!(pos->y < bottom)) {
        depthY = top - pos->y;
        if (!(depthY < 0.0f)) {
            inDx = inRate * (pos->x - center->x);
            inDz = pos->z - center->z;
            inDist = sqrtf(inDx * inDx + inDz * inDz);
            inDepth = inDist - inRadius;
            if (!(inDepth < 0.0f)) {
                outDx = outRate * (pos->x - center->x);
                outDz = pos->z - center->z;
                outDist = sqrtf(outDx * outDx + outDz * outDz);
                outDepth = outRadius - outDist;
                if (!(outDepth < 0.0f)) {
                    if (depthY < inDepth && depthY < outDepth && !(col->flag & 4)) {
                        pos->y = top;
                        col->vel->y = 0.0f;
                    } else {
                        if (inDepth < outDepth) {
                            radiusX = field->ring.inX - col->radius;
                            radiusZ = field->ring.inZ - col->radius;
                            angle = 180.0 * (atan2(inDx, inDz) / M_PI);
                        } else {
                            radiusX = field->ring.outX + col->radius;
                            radiusZ = field->ring.outZ + col->radius;
                            angle = 180.0 * (atan2(outDx, outDz) / M_PI);
                        }
                        pos->x = center->x + radiusX * sin(M_PI * angle / 180.0);
                        pos->z = center->z + radiusZ * cos(M_PI * angle / 180.0);
                    }
                    if (col->hook != NULL) {
                        col->hook(col, (M675_COL *)field);
                    }
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

s32 fn_1_FE84(M675_COL *col, M675_FIELD *field)
{
    float rate = field->wall.z / field->wall.x;
    float dx = rate * (col->pos->x - field->pos.x);
    float dz = col->pos->z - field->pos.z;
    float dist = sqrtf(dx * dx + dz * dz);
    float angle;

    if ((field->wall.insideF != 0 && dist > field->wall.z) || (field->wall.insideF == 0 && dist < field->wall.z)) {
        angle = 180.0 * (atan2(dx, dz) / M_PI);
        col->pos->x = field->pos.x + field->wall.x * sin(M_PI * angle / 180.0);
        col->pos->z = field->pos.z + field->wall.z * cos(M_PI * angle / 180.0);
        if (col->hook != NULL) {
            col->hook(col, (M675_COL *)field);
        }
        return TRUE;
    }
    return FALSE;
}

s32 fn_1_10170(M675_COL *col)
{
    OMOBJ *obj;
    M675_HITWORK *work;
    M675_COL **list;
    s32 i;

    if (lbl_1_bss_548 != NULL) {
        obj = lbl_1_bss_548;
        work = obj->data;
        for (list = work->col, i = 0; i < 84; i++, list++) {
            if (*list == NULL) {
                *list = col;
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_10200(M675_FIELD *field)
{
    OMOBJ *obj;
    M675_HITWORK *work;
    M675_FIELD **list;
    s32 i;

    if (lbl_1_bss_548 != NULL) {
        obj = lbl_1_bss_548;
        work = obj->data;
        for (list = work->field, i = 0; i < 10; i++, list++) {
            if (*list == NULL) {
                *list = field;
                return i + 84;
            }
        }
    }
    return -1;
}

void fn_1_10290(s32 no)
{
    OMOBJ *obj;
    M675_HITWORK *work;

    if (lbl_1_bss_548 != NULL) {
        obj = lbl_1_bss_548;
        work = obj->data;
        if (no >= 0) {
            if (no < 84) {
                work->col[no] = NULL;
            }
            no -= 84;
            if (no < 10) {
                work->field[no] = NULL;
            }
        }
    }
}

void *fn_1_10310(s32 no)
{
    OMOBJ *obj;
    M675_HITWORK *work;

    if (lbl_1_bss_548 != NULL) {
        obj = lbl_1_bss_548;
        work = obj->data;
        if (no < 0) {
            return NULL;
        }
        if (no < 84) {
            return work->col[no];
        }
        no -= 84;
        if (no < 10) {
            return work->field[no];
        }
    }
    return NULL;
}

M675_FIELD *fn_1_1039C(u32 type, s32 no)
{
    OMOBJ *obj;
    M675_HITWORK *work;
    M675_FIELD *base;
    s32 i;
    M675_FIELD *field;

    if (lbl_1_bss_548 != NULL) {
        obj = lbl_1_bss_548;
        work = obj->data;
        for (i = 0; i < 10; i++) {
            field = work->field[i];
            if (field != NULL) {
                base = field;
                if (base->type == type && base->no == no) {
                    return field;
                }
            }
        }
    }
    return NULL;
}

/* @@END@@ */
