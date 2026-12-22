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
    M675_WORK *work;
    s32 i;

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
    s32 size;
    s32 modelId = obj->mdlId[0];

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
        frame += work->unk1DC - 1;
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
    s32 temp;

    for (i = 0; i < 20; i++) {
        order[i] = lbl_1_rodata_2F0[i];
    }
    for (j = 0; j < 4; j++) {
        for (i = 1; i <= 8; i++) {
            a = i;
            b = (s32)(8.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 1;
            temp = order[a];
            order[a] = order[b];
            order[b] = (u8)temp;
            a = i + 10;
            b = (s32)(8.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 11;
            temp = order[a];
            order[a] = order[b];
            order[b] = (u8)temp;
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
typedef s32 (*M675_ACTFUNC)(M675_OBJ *work);

M675_BALLFUNC lbl_1_data_794[5] = {
    fn_1_A274,
    fn_1_A448,
    fn_1_A5B4,
    fn_1_A8EC,
    fn_1_AA48,
};
HuVecF lbl_1_data_7A8 = { 400.0f, 200.0f, 1500.0f };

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

M675_ACTFUNC lbl_1_data_7E4[4] = {
    fn_1_BE60,
    fn_1_C0B8,
    fn_1_C29C,
    fn_1_C0B8,
};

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

HuVecF lbl_1_data_7F4 = { 50.0f, 180.0f, 0.0f };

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

HuVecF lbl_1_data_800 = { 0.0f, 180.0f, 0.0f };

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

HuVecF lbl_1_data_80C = { -500.0f, 0.0f, -1000.0f };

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

OMOBJ **lbl_1_data_834[5] = {
    &lbl_1_bss_32C,
    &lbl_1_bss_328,
    &lbl_1_bss_324,
    &lbl_1_bss_32C,
    &lbl_1_bss_32C,
};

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

OMOBJ **lbl_1_data_848[3] = {
    &lbl_1_bss_32C,
    &lbl_1_bss_328,
    &lbl_1_bss_324,
};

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

/* @@END@@ */
