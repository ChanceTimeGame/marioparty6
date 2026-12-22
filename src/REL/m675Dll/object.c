/* @@HEAD@@ */
#define _MATH_H
#include "REL/m675Dll/m675.h"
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
OMOBJ *lbl_1_bss_534;
OMOBJ *lbl_1_bss_334[128];
OMOBJ *lbl_1_bss_330;
OMOBJ *lbl_1_bss_32C;
OMOBJ *lbl_1_bss_328;
OMOBJ *lbl_1_bss_324;
s32 lbl_1_bss_320;
s32 lbl_1_bss_31C;
s32 lbl_1_bss_318;

HuVecF lbl_1_data_448 = { 1500.0f, 1200.0f, -3000.0f };
HuVecF lbl_1_data_454 = { 3000.0f, 3000.0f, -6500.0f };
HuVecF lbl_1_data_460 = { 0.0f, 30.0f, 0.0f };
M675_MOTDEF lbl_1_data_46C[10] = {
    { 25, 0.2f, 0 },
    { 26, 0.2f, 0 },
    { -2 },
};
M675_MOTDEF lbl_1_data_4E4[10] = {
    { 5, 0.2f, 0x40000001 },
    { 10, 0.2f, 0x40000001 },
    { 13, 0.2f, 0x40000001 },
    { 6, 0.2f, 0x40000001 },
    { 7, 0.2f, 0 },
    { 8, 0.2f, 0 },
    { 9, 0.2f, 0 },
    { 14, 0.2f, 0 },
    { 15, 0.2f, 0x40000001 },
    { -2 },
};
M675_OBJDEF lbl_1_data_55C[11] = {
    { 1, 0, 0, 0, 1, 0x40000041, 0, 19, NULL, NULL, 0.0f, fn_1_80D0 },
    { 1, 0, 0, 1, 3, 0x40000001, 2, 20, NULL, NULL, 0.0f, fn_1_80CC },
    { 1, 0, 0, 2, 2, 0x40000041, 0, 21, NULL, &lbl_1_data_460, 0.0f, fn_1_8624 },
    { 4, 0, 1, 0, 2, 0, 1, 24, lbl_1_data_46C, NULL, 0.0f, fn_1_8FE0 },
    { 2, 1, 6, 0, 4, 0x40000001, 0, 22, NULL, &lbl_1_data_448, 0.0f, fn_1_8B64 },
    { 5, 1, 6, 2, 4, 0x40000001, 0, 22, NULL, &lbl_1_data_454, 0.0f, fn_1_8B64 },
    { 1, 0, 2, 0, 5, 0, 0, -1, NULL, NULL, 0.0f, fn_1_9CAC },
    { 1, 0, 3, 0, 5, 0, 0, -1, NULL, NULL, 0.0f, fn_1_9E18 },
    { 1, 0, 4, 0, 5, 0, 0, -1, NULL, NULL, 0.0f, fn_1_9F84 },
    { 1, 0, 5, 0, 4, 0, 0, 4, lbl_1_data_4E4, &lbl_1_data_43C, 0.0f, fn_1_ADDC },
    { -1 },
};
s32 lbl_1_data_740[4] = { 48, 56, 72, 80 };
char lbl_1_data_750[] = "inf_light";
char lbl_1_data_75A[] = "tatiiti";
HuVecF lbl_1_data_764[4] = {
    { -300.0f, 0.0f, -300.0f },
    { 300.0f, 0.0f, -300.0f },
    { 300.0f, 0.0f, 300.0f },
    { -300.0f, 0.0f, 300.0f },
};

/* @@PART1@@ */
void fn_1_7554(OMOBJMAN *objman)
{
    OMOBJ *obj;
    OMOBJ **list;
    M675_OBJMAN *work;
    M675_OBJDEF *def;
    s32 i;

    for (list = lbl_1_bss_334, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_7670);
    lbl_1_bss_534 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_OBJMAN), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M675_OBJMAN));
    lbl_1_bss_320 = 0;
    lbl_1_bss_31C = 0;
    lbl_1_bss_318 = 0;
    for (def = lbl_1_data_55C; def->num != -1; def++) {
        fn_1_7684(objman, def);
    }
}

void fn_1_766C(void)
{
}

void fn_1_7670(OMOBJ *obj)
{
    obj->objFunc = fn_1_7680;
}

void fn_1_7680(OMOBJ *obj)
{
}

void fn_1_7684(OMOBJMAN *objman, M675_OBJDEF *def)
{
    s32 i;
    OMOBJ *obj;
    M675_WORK *work;
    M675_OBJ *base;
    s32 j;
    s32 modelId;
    M675_MOTDEF *mot;
    s32 dataNum;

    for (i = 0; i < def->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 9, 0, def->func);
        fn_1_7944(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_WORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M675_WORK));
        obj->stat |= 0x100;
        base = &work->obj;
        work->def = def;
        work->index = def->index + i;
        base->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 9; j++) {
            obj->mtnId[j] = -1;
        }
        if (def->dataNum >= 0) {
            if (def->loadF) {
                modelId = fn_1_45C4(fn_1_A38(def->dataNum));
            } else {
                modelId = Hu3DModelCreate(HuDataSelHeapReadNum(fn_1_A38(def->dataNum), HU_MEMNUM_OVL, HEAP_MODEL));
            }
        } else {
            modelId = -1;
        }
        obj->mdlId[0] = modelId;
        mot = def->mot;
        if (mot != NULL) {
            for (j = 0; j < 9; j++, mot++) {
                dataNum = mot->dataNum;
                if (dataNum == -2) {
                    break;
                }
                if (dataNum != -1) {
                    obj->mtnId[j] = fn_1_46CC(modelId, fn_1_A38(dataNum));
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

void fn_1_7944(OMOBJ *obj)
{
    OMOBJ **list;
    s32 i;

    for (list = lbl_1_bss_334, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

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
                Hu3DMotionSet(modelId, motId);
                Hu3DModelAttrSet(modelId, mot->attr);
            } else {
                Hu3DMotionShiftSet(modelId, motId, 0.0f, 60.0f * mot->shift, mot->attr);
            }
            base->motNo = motNo;
        }
    }
}

void fn_1_7C64(OMOBJ *obj, s32 motNo)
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
                Hu3DMotionShapeSet(modelId, motId);
                Hu3DMotionSet(modelId, motId);
                Hu3DModelAttrSet(modelId, mot->attr);
            } else {
                Hu3DMotionShapeSet(modelId, motId);
                Hu3DMotionShiftSet(modelId, motId, 0.0f, 60.0f * mot->shift, mot->attr);
            }
            base->motNo = motNo;
        }
    }
}

BOOL fn_1_7D88(OMOBJ *obj)
{
    s32 modelId = obj->mdlId[0];

    if (Hu3DMotionEndCheck(modelId) && Hu3DMotionShiftIDGet(modelId) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_7DF0(s32 type, s32 index, char *name, HuVecF *pos, HuVecF *rot)
{
    OMOBJ *obj = fn_1_7998(type, index);
    M675_WORK *work;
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

void fn_1_7F2C(OMOBJ *obj)
{
    fn_1_7F64(obj);
    fn_1_8020(obj);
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

void fn_1_80CC(OMOBJ *obj)
{
}

/* Retail declares this with a third argument here; its definition takes two and never reads it. */
void fn_1_E48(s32 modelId, char *name, s32 flag);

void fn_1_80D0(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];
    s32 size;

    lbl_1_bss_330 = obj;
    fn_1_E48(modelId, lbl_1_data_750, 1);
    work->unk1DC = 1.5 + Hu3DMotionMaxTimeGet(modelId);
    work->unk1E0 = -1;
    size = work->unk1DC * sizeof(HuVecF) * 2;
    work->path = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(work->path, 0, size);
    obj->objFunc = fn_1_81A8;
}

/* Records the node "tatiiti" of the stage model for every frame of its motion. */
void fn_1_81A8(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    HuVecF *path = work->path;
    s32 modelId = obj->mdlId[0];
    s32 frame;

    frame = Hu3DMotionTimeGet(modelId);
    if (frame >= work->unk1DC) {
        frame = work->unk1DC - 1;
    }
    if (frame < 0) {
        frame = 0;
    }
    if (work->unk1E0 < frame) {
        work->unk1E0 = frame;
    }
    fn_1_7DF0(0, 0, lbl_1_data_75A, &path[frame * 2], &path[frame * 2 + 1]);
    path[frame * 2 + 1].y -= 90.0;
}

void fn_1_8394(s32 frameOfs, HuVecF *pos, HuVecF *rot)
{
    OMOBJ *obj = lbl_1_bss_330;
    M675_WORK *work = obj->data;
    HuVecF *path = work->path;
    s32 modelId = obj->mdlId[0];
    s32 frame;

    frame = Hu3DMotionTimeGet(modelId);
    frame += frameOfs;
    if (frame >= work->unk1DC) {
        frame -= work->unk1DC - 1;
    }
    if (frame < 0) {
        frame = work->unk1DC + frame - 1;
    }
    if (frame >= work->unk1DC) {
        frame = work->unk1DC - 1;
    }
    if (frame > work->unk1E0) {
        frame = work->unk1E0;
    }
    if (frame < 0) {
        frame = 0;
    }
    if (pos != NULL) {
        *pos = path[frame * 2];
    }
    if (rot != NULL) {
        *rot = path[frame * 2 + 1];
    }
}

void fn_1_84C4(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    M675_OBJ *base = &work->obj;
    Mtx mtx;
    HuVecF corner[4];
    HuVecF pos;
    HuVecF *p;
    HuVecF *next;
    s32 i;
    s32 j;
    float t;

    PSMTXRotRad(mtx, 'y', MTXDegToRad(base->rot.y));
    PSMTXMultVecArraySR(mtx, lbl_1_data_764, corner, 4);
    for (i = 0; i < 2; i++) {
        p = &corner[i];
        next = &corner[(i + 1) & 3];
        for (j = 0; j < 3; j++) {
            t = (1.0 / 65536.0) * (float)(s32)(u16)frand();
            pos.x = base->pos.x + p->x + t * (next->x - p->x);
            pos.y = base->pos.y;
            pos.z = base->pos.z + p->z + t * (next->z - p->z);
            fn_1_E0F0(&pos);
        }
    }
}

void fn_1_8624(OMOBJ *obj)
{
    obj->objFunc = fn_1_8634;
}

void fn_1_8634(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    M675_OBJ *base = &work->obj;

    fn_1_8394(0, &base->pos, &base->rot);
    if (work->unk1DC) {
        work->unk1DC = 0;
        work->unk1E4 = 1.0f;
        work->unk1E8 = 0.0f;
        fn_1_84C4(obj);
    }
    work->unk1E4 *= 0.95;
    work->unk1E8 = fmodf(work->unk1E8 - 10.0f, 360.0);
    base->pos.y += 25.0 * (work->unk1E4 * sin((M_PI * work->unk1E8) / 180.0));
    fn_1_7F2C(obj);
}

void fn_1_8AC4(s32 no)
{
    OMOBJ *obj = fn_1_7998(0, 2);
    M675_WORK *work;

    if (obj != NULL) {
        work = obj->data;
        work->unk1DC = no;
    }
}

void fn_1_8B64(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    M675_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    work->time = 0;
    base->pos.x = work->startPos.x * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    base->pos.y -= 200.0 * work->index;
    base->pos.z = work->startPos.z + 1500.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    obj->objFunc = fn_1_8CBC;
}

void fn_1_8CBC(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    M675_OBJ *base = &work->obj;
    float speed = 20.0f;
    s32 modelId = obj->mdlId[0];
    float angle;
    float velX;
    float velZ;

    if (--work->time <= 0) {
        work->time = (s32)(180.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 300;
        base->targetPos.x = work->startPos.x * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        base->targetPos.y = base->pos.y;
        base->targetPos.z = work->startPos.z + 1500.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    }
    angle = fn_1_49AC(&base->pos, &base->targetPos);
    base->rot.y = fn_1_47DC(base->rot.y, angle, 0.01f);
    if (fn_1_48F8(angle, base->rot.y) < 0.0) {
        angle = 10.0f;
    } else {
        angle = -10.0f;
    }
    base->rot.z = fn_1_47DC(base->rot.z, angle, 0.05f);
    velX = speed * sin((M_PI * base->rot.y) / 180.0);
    velZ = speed * cos((M_PI * base->rot.y) / 180.0);
    base->vel.x += 0.03 * (velX - base->vel.x);
    base->vel.z += 0.03 * (velZ - base->vel.z);
    PSVECAdd(&base->pos, &base->vel, &base->pos);
    Hu3DModelPosSetV(modelId, &base->pos);
    Hu3DModelRotSetV(modelId, &base->rot);
}

const HuVecF lbl_1_rodata_2B0[4] = {
    { -410.0f, 200.0f, 550.0f },
    { -100.0f, 200.0f, 550.0f },
    { 210.0f, 200.0f, 550.0f },
    { 520.0f, 200.0f, 550.0f },
};
const float lbl_1_rodata_2E0[4] = { 8.0f, 4.0f, -2.0f, -6.0f };
const u8 lbl_1_rodata_2F0[20] = { 0, 0, 0, 0, 1, 2, 2, 2, 0, 0, 0, 0, 0, 0, 1, 2, 2, 2, 0, 0 };

void fn_1_8FE0(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    u8 *order = work->unk2A0;
    s32 i;
    s32 j;
    s32 a;
    s32 b;
    u8 temp;

    for (i = 0; i < 20; i++) {
        order[i] = lbl_1_rodata_2F0[i];
    }
    for (j = 0; j < 4; j++) {
        for (i = 1; i <= 8; i++) {
            a = i;
            b = (s32)(8.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 1;
            temp = order[a];
            order[a] = order[b];
            order[b] = temp;
            a = i + 10;
            b = (s32)(8.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 11;
            temp = order[a];
            order[a] = order[b];
            order[b] = temp;
        }
    }
    work->obj.pos = lbl_1_rodata_2B0[work->index];
    work->obj.rot.y = lbl_1_rodata_2E0[work->index];
    fn_1_7F2C(obj);
    obj->objFunc = fn_1_92A0;
}

void fn_1_92A0(OMOBJ *obj)
{
    M675_WORK *work = obj->data;
    M675_OBJ *base = &work->obj;
    u8 *order = work->unk2A0;
    s32 modelId = obj->mdlId[0];
    s32 type;
    float time;
    HuVecF pos;
    OMOBJ *targetObj;
    M675_WORK *target;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->unk1D4 = 0;
            work->unk28C = 0;
            work->unk290 = 0;
            work->unk294 = 0;
            work->unk298 = 0.0f;
            work->seNo = -1;
            fn_1_7C64(obj, 0);
            Hu3DModelAttrSet(modelId, 0x40000041);
        case 1:
            if (MgSeqModeGet() == 4) {
                work->unk1D4 = 0;
                work->unk28C = 0;
            }
            if (!work->unk1DC) {
                break;
            }
            work->mode++;
            if (work->seNo == -1) {
                work->seNo = HuAudFXPlayPan(0x8B1, lbl_1_data_740[work->index]);
            }
        case 2:
            if (work->unk1DC) {
                work->unk1D4 = 30;
                work->unk294 = 1;
                work->unk298 = 1.0f;
                if (++work->unk28C >= 10) {
                    work->unk28C = 0;
                    pos = work->obj.pos;
                    pos.x -= 70.0;
                    pos.y += 550.0;
                    if (work->unk1DC == 1) {
                        type = order[work->unk290];
                        if (++work->unk290 >= 20) {
                            work->unk290 = 0;
                        }
                    } else {
                        targetObj = fn_1_7998(5, 0);
                        if (targetObj != NULL) {
                            target = targetObj->data;
                            pos.x = target->obj.pos.x - 45.0;
                        }
                        type = 4;
                    }
                    fn_1_D3DC(type, work->index, &pos);
                    HuAudFXPlayPan(0x8B2, lbl_1_data_740[work->index]);
                }
                work->unk1DC = 0;
            }
            if (--work->unk1D4 > 0) {
                break;
            }
            work->mode--;
            if (work->seNo != -1) {
                HuAudFXFadeOut(work->seNo, 1000);
                work->seNo = -1;
            }
            break;
    }
    if (fn_1_A40()) {
        work->unk294 = 0;
    }
    if (work->unk294) {
        if (base->motNo != 1) {
            fn_1_7C64(obj, 1);
            time = (work->unk29C == 0) ? 0.0 : 15.0;
            Hu3DMotionTimeSet(modelId, time);
            Hu3DMotionShapeTimeSet(modelId, time);
        }
        if ((work->unk298 -= 0.01) < 0.1) {
            work->unk298 = 0.1f;
        }
        Hu3DMotionSpeedSet(modelId, work->unk298);
        Hu3DMotionShapeSpeedSet(modelId, work->unk298);
        if (fn_1_7D88(obj)) {
            Hu3DMotionTimeSet(modelId, 0.0f);
            Hu3DMotionShapeTimeSet(modelId, 0.0f);
            if (work->unk298 <= 0.11) {
                work->unk294 = 0;
            }
        }
    }
    if (!work->unk294) {
        work->unk298 = 0.0f;
        if (base->motNo != 0) {
            fn_1_7C64(obj, 0);
            Hu3DMotionTimeSet(modelId, 0.0f);
            Hu3DMotionSpeedSet(modelId, 1.0f);
            Hu3DMotionShapeTimeSet(modelId, 0.0f);
            Hu3DMotionShapeSpeedSet(modelId, 1.0f);
        }
    }
}

/* @@PART2@@ */
/* @@END@@ */
