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
OMOBJ *lbl_1_bss_4B8;
OMOBJ *lbl_1_bss_4B4;
s32 lbl_1_bss_4B0;
s32 lbl_1_bss_4AC;
M674_ZONEBOX lbl_1_bss_3E0[3];
s32 lbl_1_bss_378[26];
OMOBJ *lbl_1_bss_310[26];

HuVecF lbl_1_data_270[2] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 160.0f, -850.0f },
};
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
    { 1, 0, 5, 0, 3, 0, 1, 4, lbl_1_data_2C4, &lbl_1_data_270[1], 0.0f, fn_1_BDC8 },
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

/* Wanders: a random target every 3 to 5 seconds, moves in the last 180 frames of each move cycle. */
void fn_1_A400(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    float speed = 0.8333333f;
    s32 modelId = obj->mdlId[0];
    float angle;
    float velX;
    float velZ;

    if (--work->unk1EC <= 0) {
        work->unk1EC = (s32)(120.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 180;
        base->target.x = 800.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        base->target.y = base->pos.y;
        base->target.z = 800.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    }
    if (--work->time <= 0) {
        work->time = (s32)(120.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 240;
    }
    if (work->time <= 180) {
        angle = fn_1_4D7C(&base->pos, &base->target);
        velX = speed * sin(M_PI * angle / 180.0);
        velZ = speed * cos(M_PI * angle / 180.0);
    } else {
        velX = velZ = 0.0f;
    }
    base->vel.x += 0.1 * (velX - base->vel.x);
    base->vel.z += 0.1 * (velZ - base->vel.z);
    PSVECAdd(&base->pos, &base->vel, &base->pos);
    Hu3DModelPosSetV(modelId, &base->pos);
}

void fn_1_A730(M674_WORK *work, s32 dataNo, s32 num)
{
    s32 size = num * sizeof(M674_POINT);
    M674_POINT *point = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    s32 i;

    memset(point, 0, size);
    work->point = point;
    for (i = 0; i < num; i++, point++) {
        point->mdlId = fn_1_4994(fn_1_E18(dataNo));
        Hu3DModelAttrSet(point->mdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_A7CC(s32 playerNo, HuVecF *pos)
{
    HuVecF scrPos;

    fn_1_10150(playerNo, &scrPos.x, &scrPos.y);
    scrPos.z = 1000.0f;
    scrPos.y += 30.0;
    Hu3D2Dto3D(&scrPos, 1, pos);
}

void fn_1_A83C(OMOBJ *obj)
{
    M674_WORK *work = obj->data;

    lbl_1_bss_4B8 = obj;
    fn_1_A730(work, 1, 32);
    lbl_1_bss_4B0 = 0;
    obj->objFunc = fn_1_A8FC;
}

HuVecF lbl_1_data_5D4 = { -45.0f, 245.0f, 25.0f };

void fn_1_A8FC(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_POINT *point = work->point;
    s32 i;
    HuVecF pos;

    for (i = 0; i < 32; i++, point++) {
        switch (point->mode) {
            case 0:
                break;
            case 1:
                point->mode = 4;
                point->timer = 10;
                point->scale = 0.8f;
                point->rot.x = 0.0f;
                point->rot.y = 0.0f;
                point->rot.z = 0.0f;
                point->rotSpeed = 0.0f;
                Hu3DModelAttrReset(point->mdlId, HU3D_ATTR_DISPOFF);
                fn_1_4040(0x8AF, &point->pos);
                break;
            case 2:
                point->mode = 6;
                point->scale = 0.8f;
                point->rot.x = 0.0f;
                point->rot.y = 0.0f;
                point->rot.z = 0.0f;
                point->rotSpeed = 5.0f;
                Hu3DModelAttrReset(point->mdlId, HU3D_ATTR_DISPOFF);
                fn_1_4040(0x8AF, &point->pos);
                break;
            case 3:
                point->mode = 8;
                point->timer = 15;
                point->scale = 1.0f;
                point->rot.x = 0.0f;
                point->rot.y = 0.0f;
                point->rot.z = 0.0f;
                point->rotSpeed = 0.0f;
                Hu3DModelAttrReset(point->mdlId, HU3D_ATTR_DISPOFF);
                break;
            case 4:
                if (point->timer <= 5) {
                    point->scale += 0.05;
                }
                point->pos.y += 18.0;
                if (--point->timer > 0) {
                    break;
                }
                point->mode++;
                point->timer = 12;
            case 5:
                if (point->timer < 8) {
                    if ((point->scale -= 0.08) < 0.8) {
                        point->scale = 0.8f;
                    }
                }
                if (--point->timer > 0) {
                    break;
                }
            case 6:
                point->mode = 7;
                point->t = 0.0f;
                point->scale = 0.8f;
                point->rotSpeed = 6.0f;
                point->start = point->pos;
                fn_1_A7CC(point->playerNo, &point->end);
            case 7:
                point->t += 0.02;
                fn_1_4F84(&point->start, &point->end, point->t, &point->pos);
                if (point->t < 1.0) {
                    break;
                }
                point->mode = 0;
                fn_1_10028(point->playerNo, 1);
                Hu3DModelAttrSet(point->mdlId, HU3D_ATTR_DISPOFF);
                break;
            case 8:
                if (point->timer <= 5) {
                    point->scale += 0.05;
                }
                point->pos.y += 15.0;
                if (--point->timer > 0) {
                    break;
                }
                point->mode++;
                point->timer = 15;
            case 9:
                if (point->timer < 10) {
                    if ((point->scale -= 0.05) < 1.0) {
                        point->scale = 1.0f;
                    }
                }
                if (--point->timer > 0) {
                    break;
                }
                point->mode++;
                point->scale = 1.0f;
                PSVECAdd(&lbl_1_data_270[1], &lbl_1_data_5D4, &pos);
                point->timer = fn_1_4FDC(&point->pos, &pos, 0.5448139f, 1600.0f, &point->start);
            case 10:
                if ((point->rot.y += 3.0) > 180.0) {
                    point->rot.y = 180.0f;
                }
                if ((point->rot.z -= 3.0) < -190.0) {
                    point->rot.z = -190.0f;
                }
                point->start.y -= 0.5448138888888889;
                PSVECAdd(&point->pos, &point->start, &point->pos);
                if (point->timer <= 16) {
                    lbl_1_bss_4B0 = 1;
                }
                if (--point->timer > 0) {
                    break;
                }
                point->mode = 0;
                Hu3DModelAttrSet(point->mdlId, HU3D_ATTR_DISPOFF);
                break;
        }
        if (point->mode != 0) {
            point->rot.y += point->rotSpeed;
            Hu3DModelPosSetV(point->mdlId, &point->pos);
            Hu3DModelRotSetV(point->mdlId, &point->rot);
            Hu3DModelScaleSet(point->mdlId, point->scale, point->scale, point->scale);
        }
    }
}

void fn_1_AF30(OMOBJ *obj)
{
    M674_WORK *work = obj->data;

    lbl_1_bss_4B4 = obj;
    fn_1_A730(work, 2, 4);
    obj->objFunc = fn_1_AFE0;
}

void fn_1_AFE0(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_POINT *point = work->point;
    s32 i;
    HuVecF pos;

    for (i = 0; i < 4; i++, point++) {
        switch (point->mode) {
            case 0:
                break;
            case 1:
                point->mode++;
                point->timer = 10;
                point->scale = 1.0f;
                Hu3DModelAttrReset(point->mdlId, HU3D_ATTR_DISPOFF);
            case 2:
                if (point->timer <= 5) {
                    point->scale += 0.05;
                }
                point->pos.y += 18.0;
                if (--point->timer > 0) {
                    break;
                }
                point->mode++;
                point->timer = 15;
            case 3:
                if (point->timer < 10) {
                    if ((point->scale -= 0.05) < 1.0) {
                        point->scale = 1.0f;
                    }
                }
                if (--point->timer > 0) {
                    break;
                }
                point->mode++;
                point->t = 0.0f;
                point->timer = 5;
                Hu3DModelAttrSet(point->mdlId, HU3D_ATTR_DISPOFF);
            case 4:
                if ((point->t -= 1.0) >= 0.0) {
                    break;
                }
                point->t = 9.0f;
                pos = point->pos;
                pos.y += 30.0;
                fn_1_DB50(2, point->playerNo, &pos);
                if (--point->timer <= 0) {
                    point->mode = 0;
                }
                break;
        }
        if (point->mode != 0) {
            Hu3DModelPosSetV(point->mdlId, &point->pos);
            Hu3DModelScaleSet(point->mdlId, point->scale, point->scale, point->scale);
        }
    }
}

/* What each target object releases when hit (fn_1_B6A4): 9 the first one, 1 one point (15), 5 five points (4), 0 nothing. */
void fn_1_B27C(OMOBJ *obj)
{
    s32 no = 0;
    s32 i;

    for (i = 0; i < 26; i++) {
        lbl_1_bss_310[i] = NULL;
    }
    lbl_1_bss_378[no++] = 9;
    for (i = 0; i < 15; i++) {
        lbl_1_bss_378[no++] = 1;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_378[no++] = 5;
    }
    while (no < 26) {
        lbl_1_bss_378[no++] = 0;
    }
}

void fn_1_B37C(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 index = work->index;
    s32 modelId = obj->mdlId[0];
    M674_COLL *coll;

    lbl_1_bss_310[index] = obj;
    if (index != 0) {
        base->pos.x = 450.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        base->pos.z = 450.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        base->rot.y = 360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        work->tilt.x = 360.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        work->tilt.z = 360.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    }
    work->mdlId = fn_1_4994(fn_1_E18(24));
    Hu3DModelLayerSet(work->mdlId, 3);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
    coll = &base->coll;
    coll->attr = 1;
    coll->mask = 0x19;
    coll->type = 3;
    coll->no = index;
    coll->shape = 0;
    coll->obj = obj;
    coll->func = fn_1_BD0C;
    coll->hitFunc = NULL;
    coll->pos = &base->pos;
    coll->vel = &base->vel;
    coll->oldPos = *coll->pos;
    if (index != 0) {
        coll->radius = 100.0f;
        coll->unk3C = 1.0f;
    } else {
        coll->radius = 120.0f;
        coll->unk3C = 0.0f;
    }
    fn_1_11218(coll);
    obj->objFunc = fn_1_B6A4;
}

void fn_1_B6A4(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 index = work->index;
    s32 modelId = obj->mdlId[0];
    HuVecF pos;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (++work->time < 30) {
                break;
            }
            work->mode++;
            work->time = (s32)(90.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 30;
            base->coll.mask = 0x11;
            base->coll.radius = 60.0f;
            base->coll.unk3C = 0.0f;
        case 2:
            if (--work->time <= 0) {
                work->time = (s32)(120.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 120;
                pos = base->pos;
                pos.y += 30.0;
                fn_1_F9A4(&pos, 50.0f, 0.3f, 0.04f, 0x70);
            }
            if (!base->stompedF) {
                break;
            }
            work->mode++;
            work->time = 0;
            base->coll.attr &= ~1;
            Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(work->mdlId, HU3D_MOTATTR_PAUSE);
            fn_1_4040(0x8AE, &base->pos);
            pos = base->pos;
            switch (lbl_1_bss_378[index]) {
                case 1:
                    pos.y += 10.0;
                    fn_1_DB50(0, base->stompNo, &pos);
                    break;
                case 5:
                    pos.y -= 10.0;
                    fn_1_DB50(1, base->stompNo, &pos);
                    break;
                case 9:
                    pos.y -= 40.0;
                    fn_1_DB50(3, base->stompNo, &pos);
                    break;
            }
            pos = base->pos;
            pos.y += 30.0;
            fn_1_F9A4(&pos, 40.0f, 0.3f, 0.05f, 0xB0);
        case 3:
            if (work->time < 4) {
                pos = base->pos;
                pos.y += 30.0;
                fn_1_F660(&pos);
            }
            if (++work->time < 45) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 4:
            Hu3DModelTPLvlSet(work->mdlId, 1.0 - (float)work->time / 24.0);
            if (++work->time < 24) {
                break;
            }
            work->mode++;
            Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
            break;
    }
    base->rot.x = 3.0 * sin(M_PI * work->tilt.x / 180.0);
    base->rot.y += 0.2 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
    base->rot.z = 3.0 * sin(M_PI * work->tilt.z / 180.0);
    work->tilt.x = fmodf(2.0 + work->tilt.x, 360.0);
    work->tilt.z = fmodf(2.0 + work->tilt.z, 360.0);
}

void fn_1_BD0C(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];
    HuVecF pos = base->pos;

    pos.y -= 40.0;
    Hu3DModelPosSetV(modelId, &pos);
    Hu3DModelRotSetV(modelId, &base->rot);
    Hu3DModelPosSetV(work->mdlId, &pos);
    Hu3DModelRotSetV(work->mdlId, &base->rot);
}

void fn_1_BDC8(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    M674_COLL *coll = &base->coll;

    coll->attr = 1;
    coll->mask = 0x11;
    coll->type = 1;
    coll->no = 0;
    coll->shape = 0;
    coll->obj = obj;
    coll->func = fn_1_C11C;
    coll->hitFunc = fn_1_7660;
    coll->pos = &base->pos;
    coll->vel = &base->vel;
    coll->oldPos = *coll->pos;
    coll->radius = 80.0f;
    coll->unk3C = 1.0f;
    fn_1_11218(coll);
    base->shadowMdlId = fn_1_4994(fn_1_E18(3));
    Hu3DModelLayerSet(base->shadowMdlId, 3);
    Hu3DModelShadowSet(base->shadowMdlId);
    Hu3DModelAttrSet(base->shadowMdlId, 8);
    Hu3DModelScaleSet(base->shadowMdlId, 0.6f, 0.6f, 0.6f);
    Hu3DModelShadowDispOff(base->shadowMdlId);
    base->edgeF = 0;
    fn_1_8F80(obj, 0);
    obj->objFunc = fn_1_BFF0;
}

void fn_1_BFF0(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;

    fn_1_8894(base);
    fn_1_67B0(base);
    switch (work->mode) {
        case 0:
            work->mode++;
            base->mode = 0;
        case 1:
            if (fn_1_C2E8(base)) {
                base->coll.unk3C = 0.0f;
                work->mode++;
                base->mode = 0;
            }
            break;
        case 2:
            if (fn_1_C61C(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 3:
            if (fn_1_C7E0(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
    }
    fn_1_D8CC(obj);
    PSVECAdd(&base->pos, &base->vel, &base->pos);
}

void fn_1_C11C(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    if (base->edgeF) {
        Hu3DModelShadowDispOff(modelId);
        if (base->pos.y < 500.0) {
            Hu3DModelShadowDispOn(base->shadowMdlId);
        } else {
            Hu3DModelShadowDispOff(base->shadowMdlId);
        }
        Hu3DModelPosSetV(base->shadowMdlId, &base->pos);
    } else {
        if (base->pos.y < 500.0) {
            Hu3DModelShadowDispOn(modelId);
        } else {
            Hu3DModelShadowDispOff(modelId);
        }
        Hu3DModelShadowDispOff(base->shadowMdlId);
    }
    fn_1_9268(obj);
    fn_1_9324(obj);
}

HuVecF lbl_1_data_60C = { -1000.0f, 300.0f, 500.0f };

s32 fn_1_C2E8(M674_OBJ *base)
{
    M674_WORK *work = (M674_WORK *)base;
    s32 ret = FALSE;
    OMOBJ *obj;
    HuVecF pos;

    switch (base->mode) {
        case 0:
            lbl_1_bss_4AC = 1;
            base->mode++;
            base->time = 0;
            base->pos = lbl_1_data_60C;
            base->rot.y = 150.0f;
        case 1:
            if (++base->time < 6) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->moveMode = 0;
            obj = fn_1_8EF8(4, 0);
            if (obj != NULL) {
                M674_WORK *objWork = obj->data;
                pos = objWork->obj.pos;
            }
            pos.y += 100.0;
            base->target = pos;
        case 2:
            if (!fn_1_D5DC(base, 0.5448139f, 500.0f, 3)) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->moveMode = 0;
            base->target = work->startPos;
        case 3:
            if (!fn_1_D5DC(base, 1.0896277f, 700.0f, 18)) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->moveMode = 0;
            base->angle = 0.0f;
        case 4:
            if (!fn_1_D020(base, 0.3f)) {
                break;
            }
            if (!lbl_1_bss_4B0) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_67CC(base, 7, 1.0f);
            base->shiftF = 1;
            break;
        case 5:
            if (base->shiftF) {
                break;
            }
            base->mode++;
            base->time = 0;
            lbl_1_bss_4AC = 0;
            fn_1_67CC(base, 0, 1.0f);
        case 6:
            if (MgSeqModeGet() != 5) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->edgeF = 1;
        default:
            ret = TRUE;
    }
    return ret;
}

s32 (*lbl_1_data_634[4])(M674_OBJ *base) = { fn_1_C8BC, fn_1_CB10, fn_1_C8BC, fn_1_CCCC };

s32 fn_1_C61C(M674_OBJ *base)
{
    M674_WORK *work = (M674_WORK *)base;
    s32 ret = FALSE;
    s32 num = 4;
    s32 no;

    switch (base->mode) {
        case 0:
            base->mode++;
            base->time = 0;
            work->hitF = 0;
        case 1:
            if (MgSeqModeGet() != 5) {
                base->mode = 3;
                break;
            }
            base->mode++;
            base->actionMode = 0;
            no = work->hitF + 1;
            if (work->hitF == no) {
                no++;
            }
            if (no >= num) {
                no = 0;
            }
            work->hitF = no;
        case 2:
            if (lbl_1_data_634[work->hitF](base)) {
                base->mode--;
            }
        case 3:
            if (!fn_1_E20()) {
                break;
            }
            base->mode = 4;
            base->pos = work->startPos;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            base->rot.x = 0.0f;
            base->rot.y = 0.0f;
            base->rot.z = 0.0f;
            fn_1_67CC(base, 0, 1.0f);
            base->edgeF = 0;
        default:
            ret = TRUE;
    }
    return ret;
}

s32 fn_1_C7E0(M674_OBJ *base)
{
    s32 ret = FALSE;

    switch (base->mode) {
        case 0:
            base->mode++;
        case 1:
            if (!fn_1_F3C()) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_67CC(base, 6, 1.0f);
        case 2:
            if (++base->time < 78) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_4040(0x3A7, &base->pos);
        default:
            ret = TRUE;
    }
    return ret;
}

HuVecF lbl_1_data_644 = { 0.0f, 160.0f, -850.0f };

s32 fn_1_C8BC(M674_OBJ *base)
{
    s32 ret = FALSE;
    float speed = 2.0f;
    float angle;
    float ofs;

    switch (base->actionMode) {
        case 0:
            base->actionMode++;
            base->moveMode = 0;
            base->target = lbl_1_data_644;
        case 1:
            if (!fn_1_D5DC(base, 1.0896277f, 1500.0f, 18)) {
                break;
            }
            base->actionMode++;
            base->actionTime = 0;
            base->moveMode = 0;
            base->angle = 0.0f;
            if ((s32)frand() & 1) {
                base->actionMode++;
            }
        case 2:
            speed = -speed;
        case 3:
            angle = base->actionTime * speed;
            ofs = 100.0 * (2.4 * sin(M_PI * angle / 180.0));
            base->target.x = lbl_1_data_644.x + ofs;
            fn_1_D18C(base, 6.6666665f);
        case 4:
            if (++base->actionTime < 180) {
                break;
            }
            base->actionMode = -1;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_67CC(base, 0, 1.0f);
        default:
            ret = TRUE;
    }
    return ret;
}

HuVecF lbl_1_data_650 = { 760.0f, 80.0f, -620.0f };

s32 fn_1_CB10(M674_OBJ *base)
{
    s32 ret = FALSE;

    switch (base->actionMode) {
        case 0:
            base->actionMode++;
            base->moveMode = 0;
            base->target = lbl_1_data_650;
        case 1:
            if (!fn_1_D5DC(base, 1.0896277f, 1500.0f, 18)) {
                break;
            }
            base->actionMode++;
            base->moveMode = 0;
            base->angle = 330.0f;
        case 2:
            if (!fn_1_D020(base, 0.2f)) {
                break;
            }
            base->actionMode++;
            base->actionTime = 0;
            base->moveMode = 0;
            HuAudFXPlayVolPan(0x3A7, 90, fn_1_36BC(&base->pos));
        case 3:
            fn_1_67CC(base, 2, 1.0f);
        case 4:
            if (++base->actionTime < 120) {
                break;
            }
            base->actionMode = -1;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_67CC(base, 0, 1.0f);
        default:
            ret = TRUE;
    }
    return ret;
}

HuVecF lbl_1_data_65C = { 0.0f, 0.0f, 0.0f };

s32 fn_1_CCCC(M674_OBJ *base)
{
    OMOBJ *obj = NULL;
    M674_WORK *objWork = NULL;
    s32 ret = FALSE;

    obj = fn_1_8EF8(0, 2);
    if (obj != NULL) {
        objWork = obj->data;
        lbl_1_data_65C = objWork->obj.pos;
        lbl_1_data_65C.y += 35.0;
    }
    switch (base->actionMode) {
        case 0:
            base->actionMode++;
            base->moveMode = 0;
            base->target = lbl_1_data_65C;
        case 1:
            if (base->vel.y < 0.0 && base->pos.y < 120.0) {
                if (objWork != NULL) {
                    objWork->hitF = 1;
                }
            }
            if (!fn_1_D5DC(base, 1.0896277f, 2000.0f, 0)) {
                break;
            }
            base->actionMode++;
            base->actionTime = 0;
        case 2:
            base->pos = lbl_1_data_65C;
            if (++base->actionTime < 18) {
                break;
            }
            base->actionMode++;
            base->moveMode = 0;
            base->angle = 30.0f;
        case 3:
            base->pos = lbl_1_data_65C;
            if (!fn_1_D020(base, 0.2f)) {
                break;
            }
            base->actionMode++;
            base->actionTime = 0;
            base->moveMode = 0;
        case 4:
            base->pos = lbl_1_data_65C;
            fn_1_67CC(base, 1, 1.0f);
        case 5:
            base->pos = lbl_1_data_65C;
            if (++base->actionTime < 120) {
                break;
            }
            base->actionMode = -1;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_67CC(base, 0, 1.0f);
        default:
            ret = TRUE;
    }
    return ret;
}

/* Turns to base->angle; TRUE once there. */
s32 fn_1_D020(M674_OBJ *base, float rate)
{
    s32 ret = FALSE;

    switch (base->moveMode) {
        case 0:
            base->moveMode++;
            if (fabs(fn_1_4CC8(base->rot.y, base->angle)) > 30.0) {
                fn_1_67CC(base, 3, 1.0f);
            }
        case 1:
            base->rot.y = fn_1_4BAC(base->rot.y, base->angle, rate);
            if (fabs(fn_1_4CC8(base->rot.y, base->angle)) > 3.0) {
                break;
            }
            base->rot.y = base->angle;
            fn_1_67CC(base, 0, 1.0f);
        default:
            ret = TRUE;
    }
    return ret;
}

/* Walks to base->target, then turns to base->angle; TRUE once there. */
s32 fn_1_D18C(M674_OBJ *base, float speed)
{
    s32 idleMot = 0;
    s32 walkMot = 3;
    float dx = base->target.x - base->pos.x;
    float dz = base->target.z - base->pos.z;
    float dist = sqrtf(dx * dx + dz * dz);
    float angle;
    float velX;
    float velZ;

    if (dist < 30.0) {
        base->vel.x *= 0.8;
        base->vel.z *= 0.8;
        base->rot.y = fn_1_4BAC(base->rot.y, base->angle, 0.2f);
        if (fabs(fn_1_4CC8(base->rot.y, base->angle)) > 3.0) {
            return FALSE;
        }
        fn_1_67CC(base, idleMot, 1.0f);
        base->rot.y = base->angle;
        base->vel.x = 0.0f;
        base->vel.y = 0.0f;
        base->vel.z = 0.0f;
        return TRUE;
    }
    angle = 180.0 * (atan2(dx, dz) / M_PI);
    base->rot.y = fn_1_4BAC(base->rot.y, angle, 0.3f);
    if (dist < 50.0) {
        speed *= 0.5;
    }
    velX = speed * sin(M_PI * angle / 180.0);
    base->vel.x += 0.3 * (velX - base->vel.x);
    velZ = speed * cos(M_PI * angle / 180.0);
    base->vel.z += 0.3 * (velZ - base->vel.z);
    fn_1_67CC(base, walkMot, 1.0f);
    return FALSE;
}

/* Turns to base->target, jumps there and waits; TRUE once done. */
s32 fn_1_D5DC(M674_OBJ *base, float gravity, float height, s32 wait)
{
    s32 ret = FALSE;
    HuVecF pos;

    switch (base->moveMode) {
        case 0:
            base->moveMode++;
            base->moveTime = 0;
            base->stompWork = NULL;
            base->angle = fn_1_4D7C(&base->pos, &base->target);
        case 1:
            base->rot.y = fn_1_4BAC(base->rot.y, base->angle, 0.2f);
            if (fabs(fn_1_4CC8(base->rot.y, base->angle)) > 3.0) {
                break;
            }
            base->rot.y = base->angle;
            base->moveMode++;
            base->moveTime = 7;
            fn_1_67CC(base, 4, 1.0f);
        case 2:
            if (--base->moveTime > 0) {
                break;
            }
            base->moveMode++;
            base->jumpF = 1;
            base->moveTime = fn_1_4FDC(&base->pos, &base->target, gravity, height, &base->vel);
            fn_1_4040(0x3E1, &base->pos);
        case 3:
            base->vel.y -= gravity;
            if (base->stompWork == NULL) {
                if (base->moveTime == 7) {
                    fn_1_67CC(base, 5, 1.0f);
                }
                if (--base->moveTime > 0) {
                    break;
                }
            }
            base->moveMode++;
            base->moveTime = 0;
            base->pos = base->target;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_67CC(base, 5, 1.0f);
            pos = base->pos;
            pos.y += 10.0;
            CharEffectDustCreate(-1, 1.0f, &pos);
        case 4:
            if (++base->moveTime < wait) {
                break;
            }
            base->moveMode++;
            base->jumpF = 0;
        default:
            ret = TRUE;
    }
    return ret;
}

void fn_1_D8CC(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;

    if (base->nextMotNo != -1) {
        fn_1_8F80(obj, base->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], base->nextMotSpeed);
    }
}

void fn_1_D9FC(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    fn_1_88C8(base, modelId);
    fn_1_9268(obj);
    fn_1_9324(obj);
}

s32 fn_1_DB40(void)
{
    return lbl_1_bss_4AC;
}

/* Starts a released model: 0 one point, 1 the emitter of five points, 2 one of those points, 3 the one thrown to lbl_1_data_270[1]. */
void fn_1_DB50(s32 type, s32 playerNo, HuVecF *pos)
{
    OMOBJ *obj;
    M674_WORK *work;
    M674_POINT *point;
    s32 i;
    s32 num;

    if (type != 1) {
        obj = lbl_1_bss_4B8;
        num = 32;
    } else {
        obj = lbl_1_bss_4B4;
        num = 4;
    }
    work = obj->data;
    point = work->point;
    for (i = 0; i < num; i++, point++) {
        if (point->mode == 0) {
            switch (type) {
                case 2:
                    point->mode = 2;
                    break;
                case 3:
                    point->mode = 3;
                    break;
                default:
                    point->mode = 1;
                    break;
            }
            point->playerNo = playerNo;
            point->pos = *pos;
            break;
        }
    }
}

/* The nearest target object left within range degrees of rotY and dist; NULL if none. */
M674_OBJ *fn_1_DC2C(HuVecF *pos, float rotY, float range, float dist)
{
    M674_OBJ *base;
    s32 i;
    OMOBJ *obj;
    M674_WORK *work;
    M674_OBJ *ret = NULL;
    float min = 100000.0f;
    float dx;
    float dy;
    float dz;
    float value;

    for (i = 0; i < 26; i++) {
        obj = lbl_1_bss_310[i];
        if (obj == NULL) {
            continue;
        }
        work = obj->data;
        if (work == NULL) {
            continue;
        }
        base = &work->obj;
        if (base->stompedF) {
            continue;
        }
        dx = base->pos.x - pos->x;
        dy = base->pos.y - pos->y;
        dz = base->pos.z - pos->z;
        if (range < 180.0) {
            value = 180.0 * (atan2(dx, dz) / M_PI);
            value = fmodf(value - rotY, 360.0);
            if (value < 0.0f) {
                value += 360.0f;
            }
            if (value > range && value < 360.0f - range) {
                continue;
            }
        }
        value = sqrtf(dx * dx + dy * dy + dz * dz);
        if (value > dist) {
            continue;
        }
        if (value < min) {
            min = value;
            ret = base;
        }
    }
    return ret;
}

/* The number of target objects left. */
s32 fn_1_DF88(void)
{
    s32 i;
    OMOBJ *obj;
    s32 num = 0;
    M674_WORK *work;
    M674_OBJ *base;

    for (i = 0; i < 26; i++) {
        obj = lbl_1_bss_310[i];
        if (obj == NULL) {
            continue;
        }
        work = obj->data;
        if (work == NULL) {
            continue;
        }
        base = &work->obj;
        if (base->stompedF) {
            continue;
        }
        num++;
    }
    return num;
}

HuVecF lbl_1_data_668 = { 0.0f, 0.0f, 0.0f };
float lbl_1_data_674 = 280.0f;

/* The number of target objects left at least lbl_1_data_674 from the centre. */
s32 fn_1_E014(void)
{
    s32 i;
    OMOBJ *obj;
    M674_OBJ *base;
    s32 num = 0;
    M674_WORK *work;

    for (i = 0; i < 26; i++) {
        obj = lbl_1_bss_310[i];
        if (obj == NULL) {
            continue;
        }
        work = obj->data;
        if (work == NULL) {
            continue;
        }
        base = &work->obj;
        if (base->stompedF) {
            continue;
        }
        if (fn_1_4E18(&lbl_1_data_668, &base->pos) < lbl_1_data_674) {
            continue;
        }
        num++;
    }
    return num;
}
