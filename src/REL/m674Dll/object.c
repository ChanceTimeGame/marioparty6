#define _MATH_H
#include "REL/m674Dll/m674.h"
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
OMOBJ *lbl_1_bss_6BC;
OMOBJ *lbl_1_bss_4BC[128];
s32 lbl_1_bss_4AC;
M674_ZONEBOX lbl_1_bss_3E0[3];
OMOBJ *lbl_1_bss_310[26];

HuVecF lbl_1_data_270 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_27C = { 0.0f, 160.0f, -850.0f };
HuVecF lbl_1_data_288 = { -150.0f, -40.0f, -500.0f };
HuVecF lbl_1_data_294 = { -1013.0f, 0.0f, -916.0f };
HuVecF lbl_1_data_2A0 = { 0.0f, -200.0f, 0.0f };
HuVecF lbl_1_data_2AC = { 0.0f, -210.0f, 0.0f };
HuVecF lbl_1_data_2B8 = { 0.0f, -330.0f, 0.0f };
M674_MOTDEF lbl_1_data_2C4[9] = {
    { 5, 0.2f, 0x40000001 },
    { 10, 0.2f, 0x40000001 },
    { 11, 0.2f, 0x40000001 },
    { 6, 0.2f, 0x40000001 },
    { 7, 0.15f, 0 },
    { 8, 0.2f, 0 },
    { 9, 0.2f, 0 },
    { 12, 0.2f, 0 },
    { -2, 0.0f, 0 },
};
M674_OBJDEF lbl_1_data_330[14] = {
    { 1, 0, 1, 0, 6, 0x40000001, 0, -1, NULL, NULL, 0.0f, fn_1_93D4 },
    { 1, 0, 0, 0, 6, 0x40000001, 2, 18, NULL, NULL, 0.0f, fn_1_957C },
    { 1, 0, 0, 1, 1, 0x40000001, 0, 19, NULL, NULL, 0.0f, fn_1_93D0 },
    { 1, 0, 0, 2, 3, 0x40000041, 0, 20, NULL, &lbl_1_data_294, 0.0f, fn_1_9720 },
    { 1, 0, 0, 3, 6, 0x40000001, 0, 21, NULL, NULL, 0.0f, fn_1_95E0 },
    { 1, 0, 0, 4, 6, 0x40000041, 0, 22, NULL, NULL, 0.0f, fn_1_93D0 },
    { 2, 1, 6, 0, 2, 0x40000001, 0, 25, NULL, &lbl_1_data_2A0, 0.0f, fn_1_9CF0 },
    { 2, 1, 7, 0, 2, 0x40000001, 0, 26, NULL, &lbl_1_data_2AC, 0.0f, fn_1_9CF0 },
    { 2, 1, 8, 0, 2, 0x40000001, 0, 27, NULL, &lbl_1_data_2B8, 0.0f, fn_1_A2D8 },
    { 1, 0, 2, 0, 5, 0, 0, -1, NULL, NULL, 0.0f, fn_1_A83C },
    { 1, 0, 3, 0, 5, 0, 0, -1, NULL, NULL, 0.0f, fn_1_AF30 },
    { 26, 1, 4, 0, 3, 0x40000001, 2, 23, NULL, &lbl_1_data_288, 0.0f, fn_1_B37C },
    { 1, 0, 5, 0, 3, 0, 1, 4, lbl_1_data_2C4, &lbl_1_data_27C, 0.0f, fn_1_BDC8 },
    { -1 },
};
char lbl_1_data_598[] = "inf_light";
HuVecF lbl_1_data_5A4[4] = {
    { -300.0f, 0.0f, -300.0f },
    { 300.0f, 0.0f, -300.0f },
    { 300.0f, 0.0f, 300.0f },
    { -300.0f, 0.0f, 300.0f },
};

void fn_1_8ACC(OMOBJMAN *objman)
{
    OMOBJ *obj;
    OMOBJ **list;
    M674_OBJMAN *work;
    M674_OBJDEF *def;
    s32 i;

    for (list = lbl_1_bss_4BC, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_8BD0);
    lbl_1_bss_6BC = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M674_OBJMAN), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M674_OBJMAN));
    lbl_1_bss_4AC = 0;
    fn_1_B27C(obj);
    for (def = lbl_1_data_330; def->num != -1; def++) {
        fn_1_8BE4(objman, def);
    }
}

void fn_1_8BCC(void)
{
}

void fn_1_8BD0(OMOBJ *obj)
{
    obj->objFunc = fn_1_8BE0;
}

void fn_1_8BE0(OMOBJ *obj)
{
}

void fn_1_8BE4(OMOBJMAN *objman, M674_OBJDEF *def)
{
    s32 i;
    OMOBJ *obj;
    M674_WORK *work;
    M674_OBJ *base;
    s32 j;
    s32 modelId;
    M674_MOTDEF *mot;
    s32 dataNum;

    for (i = 0; i < def->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 8, 0, def->func);
        fn_1_8EA4(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M674_WORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M674_WORK));
        obj->stat |= 0x100;
        base = &work->obj;
        work->def = def;
        work->index = def->index + i;
        base->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 8; j++) {
            obj->mtnId[j] = -1;
        }
        if (def->dataNum >= 0) {
            if (def->loadF) {
                modelId = fn_1_4994(fn_1_E18(def->dataNum));
            } else {
                modelId = Hu3DModelCreate(HuDataSelHeapReadNum(fn_1_E18(def->dataNum), HU_MEMNUM_OVL, HEAP_MODEL));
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
                    obj->mtnId[j] = fn_1_4A9C(modelId, fn_1_E18(dataNum));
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

void fn_1_8EA4(OMOBJ *obj)
{
    OMOBJ **list;
    s32 i;

    for (list = lbl_1_bss_4BC, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_8EF8(s32 type, s32 index)
{
    OMOBJ *obj;
    OMOBJ **list;
    s32 i;
    M674_WORK *work;

    for (list = lbl_1_bss_4BC, i = 0; i < 128; i++, list++) {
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

void fn_1_8F80(OMOBJ *obj, s32 motNo)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 modelId;
    s32 motId;
    M674_MOTDEF *mot;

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
                Hu3DMotionSet(modelId, motId);
                Hu3DModelAttrSet(modelId, mot->attr);
            } else {
                Hu3DMotionShiftSet(modelId, motId, 0.0f, 60.0f * mot->shift, mot->attr);
            }
            base->motNo = motNo;
        }
    }
}

BOOL fn_1_908C(OMOBJ *obj)
{
    s32 modelId = obj->mdlId[0];

    if (Hu3DMotionEndCheck(modelId) && Hu3DMotionShiftIDGet(modelId) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_90F4(s32 type, s32 index, char *name, HuVecF *pos, HuVecF *rot)
{
    OMOBJ *obj = fn_1_8EF8(type, index);
    M674_WORK *work;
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

void fn_1_9230(OMOBJ *obj)
{
    fn_1_9268(obj);
    fn_1_9324(obj);
}

void fn_1_9268(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    base->rot.y = fmodf(base->rot.y, 360.0);
    Hu3DModelPosSetV(modelId, &base->pos);
    Hu3DModelRotSetV(modelId, &base->rot);
}

void fn_1_9324(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;

    if (base->shiftF) {
        if (fn_1_908C(obj)) {
            base->shiftF = 0;
            base->unk10C = 0;
        }
    } else {
        base->unk10C = 0;
    }
    work->motCnt++;
}

void fn_1_93D0(OMOBJ *obj)
{
}

void fn_1_93D4(OMOBJ *obj)
{
    static const M674_ZONEBOX box = { 1, 4, 2, 0, 10, NULL, NULL, NULL, { 0.0f, 0.0f, 0.0f }, -500.0f, 580.0f, 600.0f, 600.0f, 1200.0f,
        1200.0f };
    static const M674_ZONERING ringA = { 1, 4, 2, 1, 11, NULL, NULL, NULL, { 0.0f, 0.0f, 30.0f }, 680.0f, 700.0f, 1 };
    static const M674_ZONERING ringB = { 1, 8, 2, 2, 11, NULL, NULL, NULL, { 0.0f, 0.0f, 0.0f }, 520.0f, 520.0f, 1 };
    M674_WORK *work = obj->data;
    M674_ZONEBOX *zone = lbl_1_bss_3E0;

    memset(zone, 0, sizeof(lbl_1_bss_3E0));
    *zone = box;
    fn_1_112A8(zone++);
    *(M674_ZONERING *)zone = ringA;
    fn_1_112A8(zone++);
    *(M674_ZONERING *)zone = ringB;
    fn_1_112A8(zone++);
    obj->objFunc = fn_1_9578;
}

void fn_1_9578(OMOBJ *obj)
{
}

/* Retail declares this with a third argument here; its definition takes two and never reads it. */
void fn_1_1218(s32 modelId, char *name, s32 flag);

void fn_1_957C(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];

    fn_1_1218(modelId, lbl_1_data_598, 1);
    obj->objFunc = fn_1_95DC;
}

void fn_1_95DC(OMOBJ *obj)
{
}

void fn_1_95E0(OMOBJ *obj)
{
    obj->objFunc = fn_1_95F0;
}

void fn_1_95F0(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];

    switch (work->mode) {
        case 0:
            work->mode++;
            Hu3DMotionTimeSet(modelId, 0.0f);
            Hu3DModelAttrSet(modelId, 0x40000002);
            break;
        case 1:
            if (fn_1_DB40()) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 2:
            if (++work->time < 12) {
                break;
            }
            work->mode++;
            Hu3DModelAttrReset(modelId, 0x40000002);
        case 3:
            if (!fn_1_E20()) {
                break;
            }
            work->mode++;
            Hu3DMotionTimeSet(modelId, 0.0f);
            Hu3DModelAttrSet(modelId, 0x40000002);
            break;
    }
}

void fn_1_9720(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;

    base->rot.y = -30.0f;
    work->tilt.x = 0.0f;
    work->tilt.z = 0.0f;
    obj->objFunc = fn_1_9780;
}

void fn_1_9780(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    HuVecF pos;
    float speed;

    if (work->hitF) {
        work->hitF = 0;
        work->amp = 1.0f;
        work->angle = 0.0f;
        pos = base->pos;
        fn_1_F9A4(&pos, 120.0f, 3.0f, 0.05f, 0xA0);
        fn_1_9B90(obj);
    }
    work->amp *= 0.95;
    work->angle = fmodf(work->angle - 10.0f, 360.0);
    speed = 1.5 + 3.0 * work->amp;
    base->rot.x = speed * sin(M_PI * work->tilt.x / 180.0);
    base->rot.z = speed * sin(M_PI * work->tilt.z / 180.0);
    speed = 1.0 + 1.5 * work->amp;
    work->tilt.x = fmodf(work->tilt.x + speed, 360.0);
    work->tilt.z = fmodf(work->tilt.z + 1.5 * speed, 360.0);
    base->pos.y = work->startPos.y + 25.0 * (work->amp * sin(M_PI * work->angle / 180.0));
    fn_1_9230(obj);
}

/* Splashes along the platform's four sides */
void fn_1_9B90(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    Mtx rot;
    HuVecF corner[4];
    HuVecF pos;
    HuVecF *a;
    HuVecF *b;
    s32 i;
    s32 j;
    float t;

    PSMTXRotRad(rot, 'y', MTXDegToRad(base->rot.y));
    PSMTXMultVecArraySR(rot, lbl_1_data_5A4, corner, 4);
    for (i = 0; i < 4; i++) {
        a = &corner[i];
        b = &corner[(i + 1) & 3];
        for (j = 0; j < 4; j++) {
            t = (1.0 / 65536.0) * (float)(s32)(u16)frand();
            pos.x = base->pos.x + a->x + t * (b->x - a->x);
            pos.y = base->pos.y;
            pos.z = base->pos.z + a->z + t * (b->z - a->z);
            fn_1_F660(&pos);
        }
    }
}

void fn_1_9CF0(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];
    float scale;

    work->unk1EC = 0;
    base->pos.x += 1000.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    base->pos.y -= 15.0 * work->index;
    base->pos.z += 1000.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    base->rot.y = 360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()) - 180.0;
    scale = 0.2 + 0.2 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
    Hu3DModelScaleSet(modelId, scale, scale, scale);
    obj->objFunc = fn_1_9F44;
}

void fn_1_9F44(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    float speed = 2.5f;
    float angle;
    float x;
    float z;

    if (--work->unk1EC <= 0) {
        work->unk1EC = (s32)(120.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 60;
        base->target.x = 1000.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        base->target.y = base->pos.y;
        base->target.z = 1000.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    }
    angle = fn_1_4D7C(&base->pos, &base->target);
    base->rot.y = fn_1_4BAC(base->rot.y, angle, 0.02f);
    x = speed * sin(M_PI * base->rot.y / 180.0);
    base->vel.x += 0.1 * (x - base->vel.x);
    z = speed * cos(M_PI * base->rot.y / 180.0);
    base->vel.z += 0.1 * (z - base->vel.z);
    PSVECAdd(&base->pos, &base->vel, &base->pos);
    fn_1_9230(obj);
}

void fn_1_A2D8(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    work->unk1EC = 0;
    work->time = 0;
    base->pos.x += 800.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    base->pos.z += 800.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    obj->objFunc = fn_1_A400;
}
