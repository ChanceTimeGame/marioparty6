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
s32 lbl_1_bss_4A8[15][5];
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
    obj->objFunc = fn_1_10408;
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
    s32 i;
    s32 j;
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
                right = row * 5 + 1;
                right = j + right;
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
/* @@END@@ */
