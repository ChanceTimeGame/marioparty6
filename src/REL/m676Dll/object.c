/* @@HEAD@@ */
#define _MATH_H
#include "REL/m676Dll/m676.h"
#include "string.h"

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

#include "datadir_enum.h"

/* CodeWarrior emits .bss in reverse definition order. */
OMOBJ *lbl_1_bss_10A0;
OMOBJ *lbl_1_bss_EA0[128];
OMOBJ *lbl_1_bss_E9C;
OMOBJ *lbl_1_bss_E98;
OMOBJ *lbl_1_bss_E94;
s32 lbl_1_bss_E90;
s32 lbl_1_bss_E8C;
s32 lbl_1_bss_E88;
M676_FIELD lbl_1_bss_E40[1];
s32 lbl_1_bss_E3C;
M676_RAIL lbl_1_bss_C7C[7 * 4];
M676_CROSS lbl_1_bss_5EC[14 * 5];
OMOBJ *lbl_1_bss_5D8[5];
s32 lbl_1_bss_5D4;
s32 lbl_1_bss_4A8[15 * 5];
s32 lbl_1_bss_494[5];
s32 lbl_1_bss_480[5];

HuVecF lbl_1_data_2D0[2] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 151.0f, 5200.0f },
};
HuVecF lbl_1_data_2E8 = { -1400.0f, 10.0f, 800.0f };
HuVecF lbl_1_data_2F4 = { -1300.0f, 0.0f, 1500.0f };
M676_MOTDEF lbl_1_data_300[9] = {
    { 4, 0.2f, 0x40000001 },
    { 9, 0.2f, 0x40000001 },
    { 10, 0.2f, 0x40000001 },
    { 5, 0.2f, 0x40000001 },
    { 6, 0.2f, 0 },
    { 7, 0.2f, 0 },
    { 8, 0.2f, 0 },
    { 11, 0.2f, 0 },
    { -2 },
};
M676_OBJDEF lbl_1_data_36C[19] = {
    { 1, 0, 1, 0, 3, 0, 0, -1, NULL, NULL, 0.0f, fn_1_94A4 },
    { 1, 0, 0, 0, 3, 0x40000001, 0, 16, NULL, NULL, 0.0f, fn_1_9650 },
    { 1, 0, 0, 1, 3, 0x4000, 0, 17, NULL, NULL, 0.0f, fn_1_94A0 },
    { 1, 0, 0, 2, 0, 0x40000001, 0, 20, NULL, NULL, 0.0f, fn_1_94A0 },
    { 1, 0, 0, 3, 1, 0x40000041, 0, 22, NULL, &lbl_1_data_2E8, 0.0f, fn_1_96A8 },
    { 8, 1, 2, 0, 1, 0, 0, 21, NULL, &lbl_1_data_2F4, 0.0f, fn_1_9A94 },
    { 20, 1, 3, 0, 3, 0, 2, 18, NULL, NULL, 0.0f, fn_1_AF20 },
    { 1, 0, 4, 0, 4, 0, 1, 26, NULL, NULL, 0.0f, fn_1_B2F4 },
    { 1, 0, 4, 1, 4, 0, 1, 27, NULL, NULL, 0.0f, fn_1_B2F4 },
    { 1, 0, 4, 2, 4, 0, 1, 28, NULL, NULL, 0.0f, fn_1_B2F4 },
    { 1, 0, 4, 3, 4, 0, 1, 29, NULL, NULL, 0.0f, fn_1_B2F4 },
    { 1, 0, 4, 4, 4, 0, 1, 30, NULL, NULL, 0.0f, fn_1_B2F4 },
    { 5, 1, 8, 2, 7, 0x40000001, 0, 23, NULL, NULL, 0.0f, fn_1_9ED8 },
    { 15, 1, 9, 0, 1, 0x40000001, 0, 24, NULL, NULL, 0.0f, fn_1_A358 },
    { 15, 1, 10, 0, 1, 0x40000001, 0, 25, NULL, NULL, 0.0f, fn_1_A358 },
    { 1, 0, 5, 0, 4, 0, 0, -1, NULL, NULL, 0.0f, fn_1_CD50 },
    { 1, 0, 6, 0, 4, 0, 0, -1, NULL, NULL, 0.0f, fn_1_CDC0 },
    { 1, 0, 7, 0, 4, 0, 1, 3, lbl_1_data_300, &lbl_1_data_2D0[1], 0.0f, fn_1_D794 },
    { -1 },
};

/* @@PART1@@ */
/* @@PART1@@ */
void fn_1_88C0(OMOBJMAN *objman)
{
    OMOBJ *obj;
    OMOBJ **list;
    M676_OBJMAN *work;
    M676_OBJDEF *def;
    s32 i;

    for (list = lbl_1_bss_EA0, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_89F4);
    lbl_1_bss_10A0 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M676_OBJMAN), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M676_OBJMAN));
    lbl_1_bss_E90 = 0;
    lbl_1_bss_E8C = 0;
    lbl_1_bss_E88 = 0;
    fn_1_AA3C(obj);
    fn_1_B284(obj);
    fn_1_C110(obj);
    for (def = lbl_1_data_36C; def->num != -1; def++) {
        fn_1_8A58(objman, def);
    }
}

void fn_1_89F0(void)
{
}

void fn_1_89F4(OMOBJ *obj)
{
    obj->objFunc = fn_1_8A04;
}

void fn_1_8A04(OMOBJ *obj)
{
    M676_OBJMAN *work = obj->data;

    if (work->unk8 == 1) {
        fn_1_C800(obj);
    }
    work->unk8++;
}

void fn_1_8A58(OMOBJMAN *objman, M676_OBJDEF *def)
{
    s32 i;
    OMOBJ *obj;
    M676_WORK *work;
    M676_OBJ *base;
    s32 j;
    s32 modelId;
    M676_MOTDEF *mot;
    s32 dataNum;

    for (i = 0; i < def->num; i++) {
        obj = omAddObjEx(objman, 12, 2, 8, 0, def->func);
        fn_1_8D18(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M676_WORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M676_WORK));
        obj->stat |= 0x100;
        base = &work->obj;
        work->def = def;
        work->index = def->index + i;
        base->motNo = -1;
        for (j = 0; j < 2; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 8; j++) {
            obj->mtnId[j] = -1;
        }
        if (def->dataNum >= 0) {
            if (def->loadF) {
                modelId = fn_1_50A8(fn_1_1480(def->dataNum));
            } else {
                modelId = Hu3DModelCreate(HuDataSelHeapReadNum(fn_1_1480(def->dataNum), HU_MEMNUM_OVL, HEAP_MODEL));
            }
        } else {
            modelId = -1;
        }
        obj->mdlId[0] = modelId;
        mot = def->mot;
        if (mot != NULL) {
            for (j = 0; j < 8; j++, mot++) {
                dataNum = mot->dataNum;
                if (dataNum == -2) {
                    break;
                }
                if (dataNum != -1) {
                    obj->mtnId[j] = fn_1_51B0(modelId, fn_1_1480(dataNum));
                }
            }
        }
        if (def->pos != NULL) {
            base->pos = *def->pos;
        }
        work->startPos = base->pos;
        base->rot.y = def->rotY;
        if (modelId >= 0) {
            Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(modelId, def->layer);
            Hu3DModelAttrSet(modelId, def->attr);
            switch (def->shadow) {
                case 1:
                    Hu3DModelShadowSet(modelId);
                    break;
                case 2:
                    Hu3DModelShadowMapSet(modelId);
                    break;
            }
        }
    }
}

void fn_1_8D18(OMOBJ *obj)
{
    OMOBJ **list;
    s32 i;

    for (list = lbl_1_bss_EA0, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_8D6C(s32 type, s32 index)
{
    OMOBJ *obj;
    OMOBJ **list;
    M676_WORK *work;
    s32 i;

    for (list = lbl_1_bss_EA0, i = 0; i < 128; i++, list++) {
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

void fn_1_8DF4(OMOBJ *obj, s32 motNo, s32 shapeF)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    s32 modelId;
    s32 motId;
    M676_MOTDEF *mot;

    if (base->motNo != motNo && motNo < 8) {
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

void fn_1_8F2C(OMOBJ *obj, s32 motNo)
{
    fn_1_8DF4(obj, motNo, FALSE);
}

void fn_1_9038(OMOBJ *obj, s32 motNo)
{
    fn_1_8DF4(obj, motNo, TRUE);
}

BOOL fn_1_915C(OMOBJ *obj)
{
    s32 modelId = obj->mdlId[0];

    if (Hu3DMotionEndCheck(modelId) && Hu3DMotionShiftIDGet(modelId) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_91C4(s32 type, s32 index, char *name, HuVecF *pos, HuVecF *rot)
{
    OMOBJ *obj = fn_1_8D6C(type, index);
    M676_WORK *work;
    s32 modelId;
    HSF_OBJECT *hsfObj;

    if (obj == NULL) {
        return FALSE;
    }
    work = obj->data;
    modelId = obj->mdlId[0];
    hsfObj = Hu3DModelObjPtrGet(modelId, name);
    if (hsfObj != NULL) {
        pos->x = hsfObj->mesh.curr.pos.x;
        pos->y = hsfObj->mesh.curr.pos.y;
        pos->z = hsfObj->mesh.curr.pos.z;
        rot->x = hsfObj->mesh.curr.rot.x;
        rot->y = 90.0 + hsfObj->mesh.curr.rot.y;
        rot->z = hsfObj->mesh.curr.rot.z;
    }
    return !Hu3DMotionEndCheck(modelId);
}

void fn_1_9300(OMOBJ *obj)
{
    fn_1_9338(obj);
    fn_1_93F4(obj);
}

void fn_1_9338(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    base->rot.y = fmodf(base->rot.y, 360.0);
    Hu3DModelPosSetV(modelId, &base->pos);
    Hu3DModelRotSetV(modelId, &base->rot);
}

void fn_1_93F4(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;

    if (base->shiftF) {
        if (fn_1_915C(obj)) {
            base->shiftF = 0;
            base->unk114 = 0;
        }
    } else {
        base->unk114 = 0;
    }
    work->motCnt++;
}

void fn_1_94A0(OMOBJ *obj)
{
}

static const M676_BOX lbl_1_rodata_340 = {
    1, 8, 3, 0, 13, NULL, NULL, NULL, { -820.0f, 151.0f, 150.0f }, { 820.0f, 151.0f, 280.0f },
};

/* The players' area until the balls are taken. */
void fn_1_94A4(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_FIELD *field = lbl_1_bss_E40;

    memset(field, 0, sizeof(lbl_1_bss_E40));
    work->data = field;
    field->box = lbl_1_rodata_340;
    fn_1_13F54(field++);
    obj->objFunc = fn_1_958C;
}

void fn_1_958C(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_FIELD *field = work->data;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (!fn_1_1498()) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 2:
            if (fn_1_1498()) {
                break;
            }
            work->mode++;
            work->time = 0;
            field->flag = 0;
            break;
    }
}

void fn_1_9650(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];

    lbl_1_bss_E9C = obj;
    obj->objFunc = fn_1_9688;
}

void fn_1_9688(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];
}

void fn_1_96A8(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;

    base->rot.y = -20.0f;
    work->dir.x = 0.0f;
    work->dir.z = 0.0f;
    obj->objFunc = fn_1_9708;
}

/* Floats on the water. */
void fn_1_9708(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    float amp;

    work->angle *= 0.95;
    work->rollDir = fmodf(work->rollDir - 10.0f, 360.0);
    amp = 1.5 + 3.0 * work->angle;
    base->rot.x = amp * sin(M_PI * work->dir.x / 180.0);
    base->rot.z = amp * sin(M_PI * work->dir.z / 180.0);
    amp = 1.0 + 1.5 * work->angle;
    work->dir.x = fmodf(work->dir.x + amp, 360.0);
    work->dir.z = fmodf(work->dir.z + 1.5 * amp, 360.0);
    base->pos.y = work->startPos.y + 25.0 * (work->angle * sin(M_PI * work->rollDir / 180.0));
    fn_1_9300(obj);
}

void fn_1_9A94(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    Hu3DModelAttrSet(modelId, 0x4000);
    base->pos.z += 500.0 * (float)work->index;
    base->rot.y = 10.0 + 40.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
    work->dir.x = 360.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    work->dir.z = 360.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    obj->objFunc = fn_1_9C58;
}

void fn_1_9C58(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;

    base->rot.x = 3.0 * sin(M_PI * work->dir.x / 180.0);
    base->rot.z = 3.0 * sin(M_PI * work->dir.z / 180.0);
    work->dir.x = fmodf(2.0 + work->dir.x, 360.0);
    work->dir.z = fmodf(2.0 + work->dir.z, 360.0);
    fn_1_9300(obj);
}

void fn_1_9ED8(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    work->unk1C0 = 0;
    base->pos.x = 800.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    base->pos.y = 900.0 + 20.0 * work->index;
    base->pos.z = 800.0 + 4000.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
    Hu3DModelScaleSet(modelId, 0.3f, 0.3f, 0.3f);
    Hu3DModelAttrSet(modelId, 0x4000);
    obj->objFunc = fn_1_A080;
}

/* Flies to places above the way. */
void fn_1_A080(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    float speed = 8.333333f;
    s32 modelId = obj->mdlId[0];
    float angle;
    float velX;
    float velZ;

    if (--work->unk1C0 <= 0) {
        work->unk1C0 = (s32)(180.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 300;
        base->targetPos.x = 800.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        base->targetPos.y = base->pos.y;
        base->targetPos.z = 800.0 + 4000.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
    }
    angle = fn_1_5490(&base->pos, &base->targetPos);
    base->rot.y = fn_1_52C0(base->rot.y, angle, 0.01f);
    velX = speed * sin(M_PI * base->rot.y / 180.0);
    velZ = speed * cos(M_PI * base->rot.y / 180.0);
    base->vel.x += 0.1 * (velX - base->vel.x);
    base->vel.z += 0.1 * (velZ - base->vel.z);
    PSVECAdd(&base->pos, &base->vel, &base->pos);
    Hu3DModelPosSetV(modelId, &base->pos);
    Hu3DModelRotSetV(modelId, &base->rot);
}

void fn_1_A358(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];
    float scale;

    work->unk1C0 = 0;
    base->pos.x = 1000.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    base->pos.y = -200.0 - 10.0 * work->index;
    base->rot.y = 360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
    if ((work->index & 3) == 0) {
        base->pos.z = 300.0 + 1200.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
    } else {
        base->pos.z = 1000.0 + 4000.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
    }
    scale = 0.2 + 0.2 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
    Hu3DModelScaleSet(modelId, scale, scale, scale);
    Hu3DModelAttrSet(modelId, 0x4000);
    obj->objFunc = fn_1_A624;
}

/* Swims to places below the way. */
void fn_1_A624(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    float speed = 2.5f;
    float angle;
    float velX;
    float velZ;

    if (--work->unk1C0 <= 0) {
        work->unk1C0 = (s32)(120.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 60;
        base->targetPos.x = 1000.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        base->targetPos.y = base->pos.y;
        if ((work->index & 3) == 0) {
            base->targetPos.z = 300.0 + 1200.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        } else {
            base->targetPos.z = 1000.0 + 4000.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        }
    }
    angle = fn_1_5490(&base->pos, &base->targetPos);
    base->rot.y = fn_1_52C0(base->rot.y, angle, 0.02f);
    velX = speed * sin(M_PI * base->rot.y / 180.0);
    base->vel.x += 0.1 * (velX - base->vel.x);
    velZ = speed * cos(M_PI * base->rot.y / 180.0);
    base->vel.z += 0.1 * (velZ - base->vel.z);
    PSVECAdd(&base->pos, &base->vel, &base->pos);
    fn_1_9300(obj);
}

const HuVecF lbl_1_rodata_46C[4] = {
    { -600.0f, 0.0f, 800.0f },
    { -200.0f, 0.0f, 1000.0f },
    { 200.0f, 0.0f, 1200.0f },
    { 600.0f, 0.0f, 800.0f },
};

void fn_1_AA3C(OMOBJ *obj)
{
    s32 j;
    s32 i;
    M676_CROSS *cross;
    M676_RAIL *rail;

    lbl_1_bss_E3C = 0;
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 4; j++) {
            rail = &lbl_1_bss_C7C[j + i * 4];
            rail->useF = 0;
        }
    }
    for (i = 0; i < 14; i++) {
        for (j = 0; j < 5; j++) {
            cross = &lbl_1_bss_5EC[j + i * 5];
            cross->side = 0;
            cross->useBits = 0;
        }
    }
}

/* Links the two lanes beside every rail. */
void fn_1_AB10(OMOBJ *obj)
{
    s32 num[5];
    s32 i;
    s32 j;
    M676_CROSS *cross;
    M676_RAIL *rail;
    s32 row;
    s32 left;
    s32 right;

    for (j = 0; j < 5; j++) {
        num[j] = 0;
    }
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 4; j++) {
            rail = &lbl_1_bss_C7C[j + i * 4];
            if (rail->useF) {
                row = num[j]++;
                left = j + row * 5;
                row = num[j + 1]++;
                right = j + (row * 5 + 1);
                cross = &lbl_1_bss_5EC[left];
                cross->side = 1;
                cross->link = right;
                cross->pos = rail->pos;
                cross->pos.x -= 200.0;
                cross = &lbl_1_bss_5EC[right];
                cross->side = 2;
                cross->link = left;
                cross->pos = rail->pos;
                cross->pos.x += 200.0;
            }
        }
    }
    lbl_1_bss_E3C = 1;
}

/* Puts a rail on a free place. */
void fn_1_AC9C(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    M676_RAIL *rail;
    s32 x;
    s32 z;

    do {
        x = 4.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        z = 7.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        rail = &lbl_1_bss_C7C[x + z * 4];
    } while (rail->useF);
    rail->useF = 1;
    base->pos = lbl_1_rodata_46C[x];
    base->pos.z += 600.0 * (float)z;
    rail->pos = base->pos;
}

/* The next crossing on the lane of pos, -1 none. */
s32 fn_1_AE34(OMOBJ *obj, HuVecF *pos)
{
    M676_CROSS *cross;
    s32 i;
    s32 no;
    s32 lane;
    float min;

    min = 100000.0f;
    no = -1;
    if (!lbl_1_bss_E3C) {
        return -1;
    }
    lane = fn_1_F7DC(pos);
    for (i = 0; i < 14; i++) {
        cross = &lbl_1_bss_5EC[lane + i * 5];
        if (cross->side == 0) {
            continue;
        }
        if (cross->pos.z < pos->z) {
            continue;
        }
        if (cross->pos.z < min) {
            min = cross->pos.z;
            no = i;
        }
    }
    if (no == -1) {
        return -1;
    }
    return lane + no * 5;
}

void fn_1_AF20(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    Hu3DModelAttrSet(modelId, 0x4000);
    fn_1_AC9C(obj);
    fn_1_9300(obj);
    modelId = fn_1_50A8(fn_1_1480(19));
    obj->mdlId[1] = modelId;
    Hu3DModelLayerSet(modelId, 0);
    Hu3DModelAttrSet(modelId, 0x4000);
    Hu3DModelPosSetV(modelId, &base->pos);
    Hu3DModelRotSetV(modelId, &base->rot);
    obj->objFunc = fn_1_B228;
}

/* @@PART2@@ */
void fn_1_B228(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;

    if (!lbl_1_bss_E3C) {
        fn_1_AB10(lbl_1_bss_10A0);
    }
}

void fn_1_B284(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        lbl_1_bss_5D8[i] = NULL;
    }
}

void fn_1_B2C4(OMOBJ *obj)
{
    M676_WORK *work = obj->data;

    lbl_1_bss_5D8[work->index] = obj;
}

const HuVecF lbl_1_rodata_4C4[5] = {
    { -800.0f, 210.0f, 430.0f },
    { -400.0f, 210.0f, 430.0f },
    { 0.0f, 210.0f, 430.0f },
    { 400.0f, 210.0f, 430.0f },
    { 800.0f, 210.0f, 430.0f },
};

void fn_1_B2F4(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    M676_COL *col;

    fn_1_B2C4(obj);
    base->pos = lbl_1_rodata_4C4[work->index];
    work->startPos = base->pos;
    work->mdlId = fn_1_50A8(fn_1_1480(work->index + 31));
    Hu3DModelLayerSet(work->mdlId, 4);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
    col = &base->col;
    col->flag = 1;
    col->mask = 0x13;
    col->type = 1;
    col->no = work->index;
    col->unk10 = 0;
    col->obj = obj;
    col->func = fn_1_BFA4;
    col->hook = fn_1_BE3C;
    col->pos = &base->pos;
    col->vel = &base->vel;
    col->oldPos = *col->pos;
    col->radius = 50.0f;
    col->unk3C = 0.0f;
    fn_1_13EC4(col);
    base->shadowPos = base->pos;
    base->shadow.dispF = 1;
    base->shadow.radius = 75.0f;
    base->shadow.pos = &base->shadowPos;
    obj->objFunc = fn_1_B4B4;
}

/* A ball: rolls down its lane and changes lanes over each crossing it reaches */
void fn_1_B4B4(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    float velX;
    float velZ;
    float speed = 6.6666665f;
    s32 bit = 1 << work->index;
    M676_CROSS *cross;
    s32 no;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
            base->pos.y += 10.0;
            base->rot.x = 180.0f;
            base->rot.z = 90.0f;
            work->seNo = -1;
        case 1:
            if (!work->rideF) {
                break;
            }
            work->mode++;
            work->time = 0;
            base->pos.y -= 10.0;
            base->rot.x = -40.0f;
            base->rot.z = 0.0f;
        case 2:
            if (!fn_1_15E0()) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 3:
            if (++work->time < 60) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->angle = 0.0f;
            work->rollDir = 1.0f;
            work->dir.x = 0.0f;
            work->dir.y = 0.0f;
            work->dir.z = 0.0f;
            work->dir.x = work->dir.y = 0.0f;
            work->dir.z = 1.0f;
            work->moveF = 1;
            work->targetX = base->pos.x;
            base->col.unk3C = 0.0f;
            base->col.radius = 70.0f;
            work->seNo = fn_1_49C8(0x8B8, &base->pos, 1, 0);
        case 4:
            base->pos.x += 0.1 * (work->targetX - base->pos.x);
            if (work->breakF) {
                work->mode = 6;
                work->time = 0;
                work->obj.col.flag = 0;
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(work->mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelPosSetV(work->mdlId, &base->pos);
                if (work->seNo != -1) {
                    HuAudFXFadeOut(work->seNo, 100);
                    work->seNo = -1;
                }
                break;
            }
            no = fn_1_AE34(obj, &base->pos);
            if (no < 0) {
                break;
            }
            cross = &lbl_1_bss_5EC[no];
            if (cross->useBits & bit) {
                break;
            }
            if (fabs(base->pos.z - cross->pos.z) > 30.0) {
                break;
            }
            cross->useBits |= bit;
            if (work->waitTime > 0) {
                break;
            }
            if (cross->side == 1) {
                work->angle += 90.0;
                work->dir.x = 1.0f;
                work->dir.z = 0.0f;
            } else {
                work->angle -= 90.0;
                work->rollDir = -work->rollDir;
                work->dir.x = -1.0f;
                work->dir.z = 0.0f;
            }
            cross = &lbl_1_bss_5EC[cross->link];
            cross->useBits |= bit;
            work->mode++;
            work->lane = fn_1_F7DC(&base->pos);
            base->col.unk3C = 1.0f;
            base->col.radius = 50.0f;
            work->targetZ = cross->pos.z;
            work->moveF = 0;
        case 5:
            base->pos.z += 0.1 * (work->targetZ - base->pos.z);
            if (work->dir.x < 0.0) {
                work->targetX = lbl_1_rodata_4C4[work->lane - 1].x;
                if (base->pos.x > work->targetX) {
                    break;
                }
                work->angle += 90.0;
                work->rollDir = -work->rollDir;
            } else {
                work->targetX = lbl_1_rodata_4C4[work->lane + 1].x;
                if (base->pos.x < work->targetX) {
                    break;
                }
                work->angle -= 90.0;
            }
            work->dir.x = 0.0f;
            work->dir.z = 1.0f;
            work->moveF = 1;
            base->col.unk3C = 0.0f;
            base->col.radius = 70.0f;
            work->mode--;
            break;
        case 6:
            if (++work->time < 30) {
                break;
            }
            work->mode++;
            work->time = 0;
            base->shadow.dispF = 0;
        case 7:
            if ((work->time & 2) == 0) {
                Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
            }
            if (++work->time < 24) {
                break;
            }
            work->mode++;
            Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
            break;
    }
    if (base->col.hitF) {
        if (0.0 != !work->moveF) {
            if (work->dir.x < 0.0) {
                work->lane--;
            }
            if (work->dir.x > 0.0) {
                work->lane++;
            }
            base->vel.x = work->dir.x = -work->dir.x;
        }
        fn_1_8888(base->camNo);
    }
    base->rot.y = fn_1_52C0(base->rot.y, work->angle, 0.2f);
    if (work->stopTime > 0) {
        work->stopTime--;
        velX = velZ = 0.0f;
    } else {
        velX = work->dir.x * speed;
        velZ = work->dir.z * speed;
    }
    base->vel.x += 0.3 * (velX - base->vel.x);
    base->vel.z += 0.3 * (velZ - base->vel.z);
    if (base->pos.z > 5400.0) {
        work->goalF = 1;
        work->dir.x = 0.0f;
        work->dir.y = 0.0f;
        work->dir.z = 0.0f;
    }
    PSVECAdd(&base->pos, &base->vel, &base->pos);
    base->rot.x += 0.01 * (100.0 * base->vel.z * work->rollDir);
    base->rot.x += 0.01 * (100.0 * base->vel.x * work->rollDir);
    if (work->waitTime > 0) {
        work->waitTime--;
    }
}

s32 fn_1_BE3C(M676_COL *col, M676_COL *other)
{
    OMOBJ *obj;
    M676_WORK *work;
    M676_OBJ *base;
    OMOBJ *otherObj;
    M676_WORK *otherWork;
    M676_OBJ *otherBase;
    float side;

    if (other->unk10 == 0) {
        if (other->type == 1) {
            obj = col->obj;
            work = obj->data;
            base = &work->obj;
            otherObj = other->obj;
            otherWork = otherObj->data;
            otherBase = &otherWork->obj;
            if (work->moveF) {
                if (otherWork->moveF) {
                    if (base->pos.z < otherBase->pos.z) {
                        work->stopTime = 5;
                    }
                } else {
                    work->waitTime = 10;
                }
            } else if (otherWork->moveF) {
                side = (base->pos.x + work->dir.x < otherBase->pos.x) ? 1.0 : -1.0;
                if (side * work->dir.x < 0.0) {
                    return TRUE;
                }
            }
            col->hitF = 1;
            col->hitNo = otherWork->obj.camNo;
            fn_1_4754(0x8B9, &base->pos);
        } else {
            OMOBJ *obj2 = col->obj;
            M676_WORK *work2 = obj2->data;

            other->hitF = 1;
            other->hitNo = work2->obj.camNo;
        }
    }
    return TRUE;
}

void fn_1_BFA4(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;

    base->shadowPos = base->pos;
    base->shadowPos.y = 3.0 + lbl_1_data_2D0[1].y;
    fn_1_9338(obj);
    fn_1_93F4(obj);
}

void fn_1_C110(OMOBJ *obj)
{
    s32 i;
    s32 j;
    s32 *slot;

    lbl_1_bss_5D4 = 0;
    for (i = 0; i < 5; i++) {
        lbl_1_bss_494[i] = 0;
    }
    for (j = 0; j < 15; j++) {
        for (i = 0; i < 5; i++) {
            slot = &lbl_1_bss_4A8[i + j * 5];
            *slot = 0;
        }
    }
}

/* Orders the lanes by the coins on them, most first */
void fn_1_C1B8(void)
{
    s32 *order = lbl_1_bss_480;
    s32 i;
    s32 j;
    s32 k;
    s32 temp;
    s32 num[5];

    for (i = 0; i < 5; i++) {
        num[i] = lbl_1_bss_494[i];
        order[i] = i;
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            for (k = j + 1; k < 5; k++) {
                if (num[j] < num[k]) {
                    temp = num[j];
                    num[j] = num[k];
                    num[k] = temp;
                    temp = order[j];
                    order[j] = order[k];
                    order[k] = temp;
                }
            }
        }
    }
    lbl_1_bss_5D4 = 1;
}

const HuVecF lbl_1_rodata_558[5] = {
    { -800.0f, 180.0f, 750.0f },
    { -400.0f, 180.0f, 750.0f },
    { 0.0f, 180.0f, 750.0f },
    { 400.0f, 180.0f, 750.0f },
    { 800.0f, 180.0f, 750.0f },
};

s32 fn_1_C2E4(HuVecF *pos, s32 num)
{
    s32 lane;
    s32 no;
    s32 row;

    do {
        lane = 5.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        row = 15.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        no = lane + row * 5;
    } while (lbl_1_bss_4A8[no]);
    lbl_1_bss_4A8[no] = 1;
    *pos = lbl_1_rodata_558[lane];
    pos->z += 300.0 * (float)row;
    lbl_1_bss_494[lane] += num;
    return no;
}

void fn_1_C4A4(HuVecF *pos, float ofs, float move)
{
    s32 lane = fn_1_F7DC(pos);
    float z = pos->z + ofs;
    s32 row = (z - lbl_1_rodata_558[lane].z) / 300.0;

    if (row >= 0 && row < 15 && lbl_1_bss_4A8[lane + row * 5]) {
        pos->z = 300.0 * (float)row + lbl_1_rodata_558[lane].z;
        pos->z += move;
    }
}

void fn_1_C5D8(HuVecF *pos, float move)
{
    fn_1_C4A4(pos, move, move);
    fn_1_C4A4(pos, -150.0f, move);
}

void fn_1_C800(OMOBJ *obj)
{
    s32 i;
    s32 no;
    HuVecF pos;

    for (i = 0; i < 30; i++) {
        no = fn_1_C2E4(&pos, 1);
        fn_1_10288(0, 0, &pos, no);
    }
    for (i = 0; i < 2; i++) {
        no = fn_1_C2E4(&pos, 5);
        fn_1_10288(1, 0, &pos, no);
    }
}

void fn_1_CB74(OMOBJ *obj, s32 dataNum, s32 type, float ofsY, float height)
{
    M676_WORK *work = obj->data;
    s32 num = obj->work[0];
    M676_BALL *ball;
    M676_COL *col;
    s32 size;
    s32 i;

    size = num * sizeof(M676_BALL);
    ball = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(ball, 0, size);
    work->ball = ball;
    for (i = 0; i < num; i++, ball++) {
        ball->modelId = fn_1_50A8(fn_1_1480(dataNum));
        Hu3DModelLayerSet(ball->modelId, 4);
        Hu3DModelAttrSet(ball->modelId, 0x4000);
        Hu3DModelAttrSet(ball->modelId, HU3D_ATTR_DISPOFF);
        ball->ofsY = ofsY;
        ball->height = height;
        col = &ball->col;
        col->flag = 0;
        col->mask = 0x10;
        col->type = type;
        col->no = i;
        col->unk10 = 0;
        col->obj = obj;
        col->func = NULL;
        col->hook = NULL;
        col->pos = &ball->pos;
        col->vel = &ball->vel;
        col->oldPos = *col->pos;
        col->radius = 50.0f;
        col->unk3C = 1.0f;
        fn_1_13EC4(col);
    }
}

void fn_1_CCE0(s32 playerNo, HuVecF *out)
{
    HuVecF pos;

    fn_1_1263C(playerNo, &pos.x, &pos.y);
    pos.z = 1200.0f;
    pos.y = pos.y - 10.0;
    Hu3D2Dto3D(&pos, 1, out);
}

void fn_1_CD50(OMOBJ *obj)
{
    lbl_1_bss_E98 = obj;
    obj->work[0] = 50;
    fn_1_CB74(obj, 1, 4, 50.0f, 0.0f);
    obj->objFunc = fn_1_CE30;
}

void fn_1_CDC0(OMOBJ *obj)
{
    lbl_1_bss_E94 = obj;
    obj->work[0] = 4;
    fn_1_CB74(obj, 2, 5, -10.0f, 0.0f);
    obj->objFunc = fn_1_CE30;
}

M676_BALLFUNC lbl_1_data_6D0[4] = {
    fn_1_D030,
    fn_1_D1E4,
    fn_1_D320,
    fn_1_D488,
};

void fn_1_CE30(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_BALL *ball = work->ball;
    s32 num = obj->work[0];
    s32 i;

    if (!lbl_1_bss_5D4) {
        fn_1_C1B8();
    }
    for (i = 0; i < num; i++, ball++) {
        if (ball->mode != 0) {
            lbl_1_data_6D0[ball->type](ball);
            PSVECAdd(&ball->pos, &ball->vel, &ball->pos);
            PSVECAdd(&ball->rot, &ball->rotVel, &ball->rot);
            Hu3DModelPosSet(ball->modelId, ball->pos.x, ball->pos.y + ball->ofsY, ball->pos.z);
            Hu3DModelRotSetV(ball->modelId, &ball->rot);
            Hu3DModelScaleSet(ball->modelId, ball->scale, ball->scale, ball->scale);
        }
    }
}

void fn_1_D030(M676_BALL *ball)
{
    switch (ball->mode) {
        case 1:
            fn_1_D63C(ball);
            ball->mode++;
            ball->count = 10;
        case 2:
            if (ball->col.hitF == 0) {
                break;
            }
            ball->mode++;
            ball->time = 0.0f;
            ball->vel.y = 0.0f;
            ball->rotVel.y = 10.0f;
            ball->start = ball->pos;
            ball->no = ball->col.hitNo;
            ball->col.flag &= ~1;
            fn_1_4754(0x8BB, &ball->pos);
            break;
        case 3:
            ball->time += 0.02;
            fn_1_CCE0(ball->no, &ball->target);
            fn_1_5698(&ball->start, &ball->target, ball->time, &ball->pos);
            if (ball->time < 1.0) {
                break;
            }
            fn_1_12514(ball->no, 1);
            fn_1_D724(ball);
            fn_1_D768(ball);
            ball->mode = 0;
            break;
    }
}

void fn_1_D1E4(M676_BALL *ball)
{
    switch (ball->mode) {
        case 1:
            fn_1_D63C(ball);
            ball->mode++;
            ball->count = 10;
        case 2:
            if (ball->col.hitF == 0) {
                break;
            }
            ball->mode++;
            ball->time = 0.0f;
            ball->count = 5;
            ball->vel.y = 0.0f;
            ball->no = ball->col.hitNo;
            fn_1_D724(ball);
            break;
        case 3:
            if ((ball->time -= 1.0) >= 0.0) {
                break;
            }
            ball->time = 9.0f;
            fn_1_10288(2, ball->no, &ball->pos, -1);
            if (--ball->count > 0) {
                break;
            }
            fn_1_D768(ball);
            ball->mode = 0;
            break;
    }
}

void fn_1_D320(M676_BALL *ball)
{
    switch (ball->mode) {
        case 1:
            fn_1_D63C(ball);
            ball->mode++;
            ball->time = 0.0f;
            ball->rotVel.y = 10.0f;
            ball->start = ball->pos;
            ball->col.flag &= ~1;
            fn_1_4754(0x8BB, &ball->pos);
            break;
        case 2:
            ball->time += 0.02;
            fn_1_CCE0(ball->no, &ball->target);
            fn_1_5698(&ball->start, &ball->target, ball->time, &ball->pos);
            if (ball->time < 1.0) {
                break;
            }
            fn_1_12514(ball->no, 1);
            fn_1_D724(ball);
            ball->mode = 0;
            break;
    }
}

void fn_1_D488(M676_BALL *ball)
{
    switch (ball->mode) {
        case 1:
            fn_1_D63C(ball);
            ball->mode++;
            ball->count = 10;
        case 2:
            if (ball->col.hitF == 0) {
                break;
            }
            ball->mode++;
            ball->time = 0.0f;
            ball->vel.y = 0.0f;
            ball->rotVel.y = 10.0f;
            ball->start = ball->pos;
            ball->no = ball->col.hitNo;
            ball->col.flag &= ~1;
            fn_1_4754(0x8BB, &ball->pos);
            break;
        case 3:
            ball->time += 0.02;
            fn_1_CCE0(ball->no, &ball->target);
            fn_1_5698(&ball->start, &ball->target, ball->time, &ball->pos);
            if (ball->time < 1.0) {
                break;
            }
            fn_1_12514(ball->no, 1);
            fn_1_D724(ball);
            fn_1_D768(ball);
            ball->mode = 0;
            break;
    }
}

void fn_1_D63C(M676_BALL *ball)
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

void fn_1_D724(M676_BALL *ball)
{
    ball->col.flag &= ~1;
    Hu3DModelAttrSet(ball->modelId, HU3D_ATTR_DISPOFF);
}

void fn_1_D768(M676_BALL *ball)
{
    if (ball->slot >= 0) {
        lbl_1_bss_4A8[ball->slot] = 0;
    }
}

typedef s32 (*M676_ACTFUNC)(M676_OBJ *base);

void fn_1_D794(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    fn_1_8F2C(obj, 0);
    base->shadowPos = base->pos;
    base->shadow.dispF = 1;
    base->shadow.radius = 65.0f;
    base->shadow.pos = &base->shadowPos;
    obj->objFunc = fn_1_D8E4;
}

void fn_1_D8E4(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;

    fn_1_8690(base);
    fn_1_6CA4(base);
    switch (work->mode) {
        case 0:
            work->mode++;
            base->mode = 0;
        case 1:
            if (fn_1_DB74(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 2:
            if (fn_1_E024(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 3:
            if (fn_1_E184(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
    }
    fn_1_F548(obj);
    PSVECAdd(&base->pos, &base->vel, &base->pos);
    fn_1_DA08(obj);
}

void fn_1_DA08(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;

    base->shadowPos = base->pos;
    base->shadowPos.y = 1.0 + lbl_1_data_2D0[1].y;
    fn_1_9338(obj);
    fn_1_93F4(obj);
}

HuVecF lbl_1_data_6E0[6] = {
    { 0.0f, 151.0f, 5550.0f },
    { -400.0f, 151.0f, 4600.0f },
    { 0.0f, 151.0f, 3800.0f },
    { 400.0f, 151.0f, 2600.0f },
    { 0.0f, 151.0f, 1450.0f },
    { 0.0f, 151.0f, -200.0f },
};
float lbl_1_data_728[6] = { 150.0f, 150.0f, 165.0f, 204.0f, 165.0f, 150.0f };


/* The referee's way to the start */
s32 fn_1_DB74(M676_OBJ *base)
{
    M676_WORK *work = (M676_WORK *)base;
    s32 num = 6;
    s32 ret = FALSE;
    s32 turnF;

    switch (base->mode) {
        case 0:
            lbl_1_bss_E8C = 1;
            base->mode++;
            base->time = 0;
            base->pos = lbl_1_data_6E0[0];
            base->rot.y = 0.0f;
        case 1:
            if (++base->time < 18) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_6CC0(base, 7, 1.0f);
            base->shiftF = 1;
        case 2:
            if (++base->time > 180) {
                lbl_1_bss_E88 = 1;
            }
            if (base->shiftF) {
                break;
            }
            base->mode++;
            base->time = 1;
            lbl_1_bss_E88 = 1;
        case 3:
            base->mode++;
            base->actMode = 0;
            base->targetPos = lbl_1_data_6E0[base->time];
            fn_1_C5D8(&base->targetPos, lbl_1_data_728[base->time]);
        case 4:
            turnF = (base->time == 1) ? TRUE : FALSE;
            if (!fn_1_F214(base, 1.0896277f, 500.0f, 6, turnF)) {
                break;
            }
            if (++base->time < num) {
                lbl_1_bss_E8C = 0;
                base->mode--;
                break;
            }
            base->mode++;
            base->time = 0;
            base->actMode = 0;
            base->targetRotY = 0.0f;
        case 5:
            if (!fn_1_EC00(base, 0.3f)) {
                break;
            }
            base->mode++;
            base->time = 0;
            lbl_1_bss_E8C = 0;
        case 6:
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

M676_ACTFUNC lbl_1_data_75C[3] = {
    fn_1_E260,
    fn_1_E4D4,
    fn_1_EAC8,
};

s32 fn_1_E024(M676_OBJ *base)
{
    M676_WORK *work = (M676_WORK *)base;
    s32 ret = FALSE;
    s32 num = 3;

    switch (base->mode) {
        case 0:
            base->mode++;
            base->time = 0;
            work->lane = 0;
            base->subMode = 0;
        case 1:
            if (!lbl_1_data_75C[work->lane](base)) {
                break;
            }
            base->subMode = 0;
            if (++work->lane < num) {
                break;
            }
            base->mode++;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            base->rot.x = 0.0f;
            base->rot.y = 0.0f;
            base->rot.z = 0.0f;
            fn_1_6CC0(base, 0, 1.0f);
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

s32 fn_1_E184(M676_OBJ *base)
{
    s32 ret = FALSE;

    switch (base->mode) {
        case 0:
            base->mode++;
        case 1:
            if (!fn_1_1650()) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_6CC0(base, 6, 1.0f);
        case 2:
            if (++base->time < 78) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_4754(0x3A7, &base->pos);
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

HuVecF lbl_1_data_768 = { 0.0f, 151.0f, -200.0f };

s32 fn_1_E260(M676_OBJ *base)
{
    s32 ret = FALSE;
    float speed = 2.0f;
    float angle;
    float ofs;

    switch (base->subMode) {
        case 0:
            base->subMode++;
            base->subTime = 0;
            base->actMode = 0;
            base->targetRotY = 0.0f;
            base->targetPos = lbl_1_data_768;
            if ((s32)frand() & 1) {
                base->subMode++;
            }
        case 1:
            speed = -speed;
        case 2:
            angle = (float)base->subTime++ * speed;
            ofs = 100.0 * (2.5 * sin(M_PI * angle / 180.0));
            base->targetPos.x = lbl_1_data_768.x + ofs;
            fn_1_ED6C(base, 5.0f);
            if (fn_1_FCA0() < 450.0) {
                break;
            }
            base->subMode++;
            base->subTime = 0;
            base->actMode = 0;
            base->targetRotY = 0.0f;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_6CC0(base, 0, 1.0f);
        case 3:
            fn_1_EC00(base, 0.2f);
            if (++base->subTime < 30) {
                break;
            }
            base->subMode++;
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

s32 fn_1_E4D4(M676_OBJ *base)
{
    s32 ret = FALSE;
    s32 lane;
    float z;
    s32 cur;

    switch (base->subMode) {
        case 0:
            base->subMode++;
            base->subTime = 0;
            base->actMode = 0;
            base->targetRotY = 0.0f;
            fn_1_6CC0(base, 0, 1.0f);
        case 1:
            if (!fn_1_EC00(base, 0.2f)) {
                break;
            }
            if (MgSeqModeGet() != 5) {
                break;
            }
            if (++base->subTime < 30) {
                break;
            }
            base->subMode++;
            base->subTime = 0;
        case 2:
            if (++base->subTime < 18) {
                break;
            }
            z = fn_1_FCA0();
            if (z > 5000.0) {
                z = 5000.0f;
            }
            if (z - base->pos.z < 150.0) {
                break;
            }
            cur = fn_1_F7DC(&base->pos);
            lane = cur + (s32)(2.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000)));
            if (lane < 0) {
                lane = 0;
            }
            if (lane >= 5) {
                lane = 4;
            }
            if (lane == cur) {
                if (lane < 2) {
                    lane++;
                } else {
                    lane--;
                }
            }
            base->subMode++;
            base->subTime = 0;
            base->actMode = 0;
            base->targetPos.x = lbl_1_rodata_4C4[lane].x;
            base->targetPos.y = lbl_1_data_2D0[1].y;
            base->targetPos.z = z - 150.0;
            fn_1_C5D8(&base->targetPos, -150.0f);
        case 3:
            if (!fn_1_F214(base, 1.0896277f, 500.0f, 12, TRUE)) {
                break;
            }
            base->subMode++;
            base->actMode = 0;
            base->targetRotY = 0.0f;
        case 4:
            if (MgSeqModeGet() != 5) {
                fn_1_6CC0(base, 0, 1.0f);
                ret = TRUE;
                break;
            }
            if (!fn_1_EC00(base, 0.2f)) {
                break;
            }
            z = fn_1_FCA0();
            if (z - base->pos.z > 350.0) {
                base->subMode = 2;
                fn_1_6CC0(base, 0, 1.0f);
                break;
            }
            base->subMode++;
            base->subTime = 0;
            base->actMode = 0;
            HuAudFXPlayVolPan(0x3A7, 88, fn_1_3DD0(&base->pos));
        case 5:
            fn_1_6CC0(base, 2, 1.0f);
        case 6:
            if (MgSeqModeGet() != 5) {
                fn_1_6CC0(base, 0, 1.0f);
                ret = TRUE;
                break;
            }
            if (++base->subTime < 90) {
                break;
            }
            base->subMode = 2;
            fn_1_6CC0(base, 0, 1.0f);
            break;
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

HuVecF lbl_1_data_790 = { 0.0f, 151.0f, 5200.0f };

s32 fn_1_EAC8(M676_OBJ *base)
{
    s32 ret = FALSE;

    switch (base->subMode) {
        case 0:
            base->subMode++;
        case 1:
            if (MgSeqModeGet() != 7) {
                break;
            }
            base->subMode++;
            base->subTime = 0;
            base->actMode = 0;
            base->targetPos = lbl_1_data_790;
        case 2:
            if (!fn_1_F214(base, 1.0896277f, 500.0f, 18, TRUE)) {
                break;
            }
            base->subMode++;
            base->actMode = 0;
            base->targetRotY = 0.0f;
        case 3:
            if (!fn_1_EC00(base, 0.2f)) {
                break;
            }
            base->subMode++;
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

s32 fn_1_EC00(M676_OBJ *base, float rate)
{
    s32 ret = FALSE;

    switch (base->actMode) {
        case 0:
            base->actMode++;
            if (fabs(fn_1_53DC(base->rot.y, base->targetRotY)) > 30.0) {
                fn_1_6CC0(base, 3, 1.0f);
            }
        case 1:
            base->rot.y = fn_1_52C0(base->rot.y, base->targetRotY, rate);
            if (fabs(fn_1_53DC(base->rot.y, base->targetRotY)) > 3.0) {
                break;
            }
            base->rot.y = base->targetRotY;
            fn_1_6CC0(base, 0, 1.0f);
        default:
            ret = TRUE;
            break;
    }
    return ret;
}

s32 fn_1_ED6C(M676_OBJ *base, float speed)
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
        base->rot.y = fn_1_52C0(base->rot.y, base->targetRotY, 0.2f);
        if (fabs(fn_1_53DC(base->rot.y, base->targetRotY)) > 3.0) {
            return FALSE;
        }
        fn_1_6CC0(base, motStand, 1.0f);
        base->rot.y = base->targetRotY;
        base->vel.x = 0.0f;
        base->vel.y = 0.0f;
        base->vel.z = 0.0f;
        return TRUE;
    }
    angle = 180.0 * (atan2(dx, dz) / M_PI);
    base->rot.y = fn_1_52C0(base->rot.y, angle, 0.3f);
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
        HuAudFXPlayVolPan(0x3A5, 88, fn_1_3DD0(&base->pos));
    }
    fn_1_6CC0(base, motWalk, 1.0f);
    return FALSE;
}

s32 fn_1_F214(M676_OBJ *base, float gravity, float height, s32 wait, s32 turnF)
{
    s32 ret = FALSE;
    HuVecF pos;

    switch (base->actMode) {
        case 0:
            base->actMode++;
            base->actTime = 0;
            base->targetRotY = fn_1_5490(&base->pos, &base->targetPos);
        case 1:
            if (turnF) {
                base->rot.y = fn_1_52C0(base->rot.y, base->targetRotY, 0.2f);
                if (fabs(fn_1_53DC(base->rot.y, base->targetRotY)) > 3.0) {
                    break;
                }
                base->rot.y = base->targetRotY;
            }
            base->actMode++;
            base->actTime = 7;
            fn_1_6CC0(base, 4, 1.0f);
        case 2:
            if (!turnF) {
                base->rot.y = fn_1_52C0(base->rot.y, base->targetRotY, 0.2f);
            }
            if (--base->actTime > 0) {
                break;
            }
            base->actMode++;
            base->actTime = fn_1_56F0(&base->pos, &base->targetPos, gravity, height, &base->vel);
            base->jumpF = 1;
            fn_1_4754(0x3E1, &base->pos);
        case 3:
            if (!turnF) {
                base->rot.y = fn_1_52C0(base->rot.y, base->targetRotY, 0.2f);
            }
            base->vel.y -= gravity;
            if (base->actTime == 7) {
                fn_1_6CC0(base, 5, 1.0f);
            }
            if (--base->actTime > 0) {
                break;
            }
            base->actMode++;
            base->actTime = 0;
            base->jumpF = 0;
            base->pos = base->targetPos;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_6CC0(base, 5, 1.0f);
            pos = base->pos;
            pos.y += 10.0;
            CharEffectDustCreate(-1, 1.0f, &pos);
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

void fn_1_F548(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;

    if (base->nextMotNo != -1) {
        fn_1_8F2C(obj, base->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], base->nextMotSpeed);
    }
}

void fn_1_F678(OMOBJ *obj)
{
    M676_WORK *work = obj->data;
    M676_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    fn_1_86C4(base, modelId);
    fn_1_9338(obj);
    fn_1_93F4(obj);
}

s32 fn_1_F7BC(void)
{
    return lbl_1_bss_E8C;
}

s32 fn_1_F7CC(void)
{
    return lbl_1_bss_E88;
}

s32 fn_1_F7DC(HuVecF *pos)
{
    s32 lane;

    for (lane = 0; lane < 4; lane++) {
        if (pos->x < lbl_1_rodata_46C[lane].x) {
            break;
        }
    }
    return lane;
}

s32 fn_1_F828(void)
{
    s32 i;
    OMOBJ *obj;
    s32 num = 0;
    M676_WORK *work;

    for (i = 0; i < 5; i++) {
        obj = lbl_1_bss_5D8[i];
        if (obj != NULL) {
            work = obj->data;
            if (work->useF) {
                num++;
            }
        }
    }
    return num >= 4;
}

s32 fn_1_F8B4(void)
{
    s32 i;
    OMOBJ *obj;
    s32 num = 0;
    M676_WORK *work;

    for (i = 0; i < 5; i++) {
        obj = lbl_1_bss_5D8[i];
        if (obj != NULL) {
            work = obj->data;
            if (work->goalF) {
                num++;
            }
        }
    }
    return num >= 4;
}

s32 fn_1_F940(s32 no, HuVecF *pos)
{
    OMOBJ *obj = lbl_1_bss_5D8[no];
    M676_WORK *work;

    if (obj != NULL) {
        work = obj->data;
        if (pos != NULL) {
            *pos = work->obj.pos;
        }
        return work->goalF;
    }
    return 0;
}

void fn_1_F9B0(s32 no, s32 playerNo, s32 charNo)
{
    OMOBJ *obj = lbl_1_bss_5D8[no];
    M676_WORK *work;
    M676_OBJ *base;
    void *data;
    s32 animId;
    s32 modelId;

    if (obj != NULL) {
        work = obj->data;
        base = &work->obj;
        modelId = obj->mdlId[0];
        data = HuDataSelHeapReadNum(charNo + DATA_mgconst, HU_MEMNUM_OVL, HEAP_MODEL);
        animId = Hu3DAnimCreate(data, modelId, "kao");
        Hu3DAnimAttrSet(animId, 1);
        base->camNo = playerNo;
        work->rideF = 1;
    }
}

s32 fn_1_FA68(HuVecF *pos, float rotY)
{
    s32 no = fn_1_F7DC(pos);
    OMOBJ *obj = lbl_1_bss_5D8[no];
    M676_WORK *work;
    M676_OBJ *base;
    float angle;

    if (obj != NULL) {
        work = obj->data;
        base = &work->obj;
        if (work->useF) {
            return -1;
        }
        if (fn_1_552C(pos, &base->pos) > 200.0) {
            return -1;
        }
        angle = fn_1_5490(pos, &base->pos);
        if (fabs(fn_1_53DC(angle, rotY)) > 90.0) {
            return -1;
        }
        return no;
    }
    return -1;
}

s32 fn_1_FBCC(s32 no)
{
    OMOBJ *obj = lbl_1_bss_5D8[no];
    M676_WORK *work;

    if (obj != NULL) {
        work = obj->data;
        if (work->useF) {
            return -1;
        }
        work->useF = 1;
        return no;
    }
    return -1;
}

s32 fn_1_FC30(s32 no, HuVecF *pos)
{
    OMOBJ *obj = lbl_1_bss_5D8[no];
    M676_WORK *work;

    if (obj != NULL) {
        work = obj->data;
        if (pos != NULL) {
            *pos = work->obj.pos;
        }
        return work->useF;
    }
    return 1;
}

/* The last ball that is ridden */
float fn_1_FCA0(void)
{
    float ret = 0.0f;
    s32 num = 0;
    s32 i;
    OMOBJ *obj;
    M676_WORK *work;
    float z;

    for (i = 0; i < 5; i++) {
        obj = lbl_1_bss_5D8[i];
        work = obj->data;
        z = work->obj.pos.z;
        if (i == 0) {
            ret = z;
        }
        if (work->rideF) {
            if (num == 0) {
                ret = z;
            }
            if (z < ret) {
                ret = z;
            }
            num++;
        }
    }
    return ret;
}

/* The first ball that is ridden */
float fn_1_FD64(void)
{
    float ret = 0.0f;
    s32 num = 0;
    s32 i;
    OMOBJ *obj;
    M676_WORK *work;
    float z;

    for (i = 0; i < 5; i++) {
        obj = lbl_1_bss_5D8[i];
        work = obj->data;
        z = work->obj.pos.z;
        if (i == 0) {
            ret = z;
        }
        if (work->rideF) {
            if (num == 0) {
                ret = z;
            }
            if (z > ret) {
                ret = z;
            }
            num++;
        }
    }
    return ret;
}

s32 fn_1_FE28(s32 rank)
{
    s32 usedF = TRUE;
    s32 no;
    OMOBJ *obj;
    M676_WORK *work;

    if (rank >= 0 && rank < 5) {
        no = lbl_1_bss_480[rank];
        obj = lbl_1_bss_5D8[no];
        if (obj != NULL) {
            work = obj->data;
            if (!work->useF) {
                usedF = FALSE;
            }
        }
    }
    if (usedF) {
        for (no = 0; no < 5; no++) {
            obj = lbl_1_bss_5D8[no];
            if (obj != NULL) {
                work = obj->data;
                if (!work->useF) {
                    break;
                }
            }
        }
    }
    if (no < 0) {
        no = 0;
    }
    if (no >= 5) {
        no = 0;
    }
    return no;
}

/* The nearest ball within range of an angle */
OMOBJ *fn_1_FF18(HuVecF *pos, float rotY, float range, float maxDist, OMOBJ *skipObj)
{
    OMOBJ *ret = NULL;
    float near = 100000.0f;
    OMOBJ *obj;
    M676_OBJ *base;
    M676_WORK *work;
    s32 i;
    float dx;
    float dy;
    float dz;
    float angle;

    for (i = 0; i < 5; i++) {
        obj = lbl_1_bss_5D8[i];
        if (obj != NULL && obj != skipObj) {
            work = obj->data;
            if (work != NULL && !work->breakF) {
                base = &work->obj;
                dx = base->pos.x - pos->x;
                dy = base->pos.y - pos->y;
                dz = base->pos.z - pos->z;
                if (range < 180.0) {
                    angle = 180.0 * (atan2(dx, dz) / M_PI);
                    angle = fmodf(angle - rotY, 360.0);
                    if (angle < 0.0f) {
                        angle += 360.0f;
                    }
                    if (angle > range && angle < 360.0f - range) {
                        continue;
                    }
                }
                angle = sqrtf(dx * dx + dz * dz);
                if (!(angle > maxDist) && angle < near) {
                    near = angle;
                    ret = obj;
                }
            }
        }
    }
    return ret;
}

void fn_1_10240(s32 no)
{
    OMOBJ *obj = lbl_1_bss_5D8[no];
    M676_WORK *work;

    if (obj != NULL) {
        work = obj->data;
        work->breakF = 1;
    }
}

OMOBJ **lbl_1_data_7A0[4] = {
    &lbl_1_bss_E98,
    &lbl_1_bss_E94,
    &lbl_1_bss_E98,
    &lbl_1_bss_E98,
};

void fn_1_10288(s32 type, s32 no, HuVecF *pos, s32 slot)
{
    OMOBJ *obj;
    M676_WORK *work;
    M676_BALL *ball;
    s32 num;
    s32 i;

    if (type >= 0 && type < sizeof(lbl_1_data_7A0) / sizeof(lbl_1_data_7A0[0])) {
        obj = *lbl_1_data_7A0[type];
        num = obj->work[0];
        work = obj->data;
        ball = work->ball;
        for (i = 0; i < num; i++, ball++) {
            if (ball->mode == 0) {
                ball->mode = 1;
                ball->type = type;
                ball->no = no;
                ball->pos = *pos;
                ball->slot = slot;
                break;
            }
        }
    }
}

/* @@END@@ */
